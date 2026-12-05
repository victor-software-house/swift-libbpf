// Writes the source lists in Package.swift and the forwarding headers under Sources/libbpf/
// from the pinned submodules. SwiftPM reads a dependency's manifest from git without its
// submodules, so the manifest itself cannot read them. Run as `mise run sources`.
import Foundation

let fileManager = FileManager.default

func parseMakeList(file path: String, variable: String) throws -> [String] {
    let text = try String(contentsOfFile: path, encoding: .utf8)
    let lines = text.components(separatedBy: "\n")
    var collecting = false
    var tokens: [String] = []
    let prefix = "\(variable)"
    for line in lines {
        var content: String?
        if !collecting {
            if line.hasPrefix(prefix),
               let eq = line.firstIndex(of: "=") {
                let lhs = line[..<eq].trimmingCharacters(in: .whitespaces)
                if lhs == variable || lhs == "\(variable) :" {
                    collecting = true
                    content = String(line[line.index(after: eq)...])
                }
            }
        } else {
            content = line
        }
        guard let part = content else { continue }
        let trimmed = part.trimmingCharacters(in: .whitespaces)
        let continues = trimmed.hasSuffix("\\")
        let body = continues ? String(trimmed.dropLast()) : trimmed
        for tok in body.split(whereSeparator: \.isWhitespace) {
            tokens.append(String(tok))
        }
        if !continues {
            break
        }
    }
    return tokens
}

func formatSwiftList(_ name: String, _ files: [String]) -> String {
    "let \(name): [String] = [\n"
        + files.map { "    \"\($0)\",\n" }.joined()
        + "]\n"
}

func extractAngleIncludes(in path: String) -> [String] {
    guard let data = fileManager.contents(atPath: path),
          let text = String(data: data, encoding: .utf8) else {
        return []
    }
    var result: [String] = []
    for rawLine in text.split(separator: "\n", omittingEmptySubsequences: false) {
        let line = rawLine.trimmingCharacters(in: .whitespaces)
        guard line.hasPrefix("#") else { continue }
        let afterHash = line.dropFirst().trimmingCharacters(in: .whitespaces)
        guard afterHash.hasPrefix("include") else { continue }
        let afterInclude = afterHash.dropFirst("include".count).trimmingCharacters(in: .whitespaces)
        guard afterInclude.hasPrefix("<"),
              let close = afterInclude.firstIndex(of: ">") else { continue }
        let header = String(afterInclude[afterInclude.index(after: afterInclude.startIndex)..<close])
        if header.hasPrefix("asm/") || header.hasPrefix("asm-generic/") || header.hasPrefix("linux/") {
            result.append(header)
        }
    }
    return result
}

func allSourceFiles(under directory: String) -> [String] {
    guard let enumerator = fileManager.enumerator(atPath: directory) else { return [] }
    var files: [String] = []
    while let entry = enumerator.nextObject() as? String {
        if entry.hasSuffix(".c") || entry.hasSuffix(".h") {
            files.append("\(directory)/\(entry)")
        }
    }
    return files.sorted()
}

func writeFile(_ path: String, contents: String) throws {
    let dir = (path as NSString).deletingLastPathComponent
    try fileManager.createDirectory(atPath: dir, withIntermediateDirectories: true)
    try contents.write(toFile: path, atomically: true, encoding: .utf8)
}

func writeFallbackHeader(targetRoot: String, header: String, depthToTarget: Int, kernelHeadersRoot: String) throws {
    let parts = header.split(separator: "/")
    let up = String(repeating: "../", count: parts.count - 1 + depthToTarget)
    let relPrefix = "\(up)kernel-headers"
    let hasX86 = fileManager.fileExists(atPath: "\(kernelHeadersRoot)/x86_64/include/\(header)")
    let hasArm = fileManager.fileExists(atPath: "\(kernelHeadersRoot)/aarch64/include/\(header)")
    let hasGen = fileManager.fileExists(atPath: "\(kernelHeadersRoot)/generic/include/\(header)")

    var lines: [String] = [
        "#if __has_include_next(<\(header)>)",
        "#include_next <\(header)>",
        "#else",
    ]
    if hasX86 || hasArm {
        if hasX86 {
            lines.append("#if defined(__x86_64__)")
            lines.append("#include \"\(relPrefix)/x86_64/include/\(header)\"")
            if hasArm {
                lines.append("#elif defined(__aarch64__)")
                lines.append("#include \"\(relPrefix)/aarch64/include/\(header)\"")
            }
            if hasGen {
                lines.append("#else")
                lines.append("#include \"\(relPrefix)/generic/include/\(header)\"")
            }
            lines.append("#endif")
        } else if hasArm {
            lines.append("#if defined(__aarch64__)")
            lines.append("#include \"\(relPrefix)/aarch64/include/\(header)\"")
            if hasGen {
                lines.append("#else")
                lines.append("#include \"\(relPrefix)/generic/include/\(header)\"")
            }
            lines.append("#endif")
        }
    } else if hasGen {
        lines.append("#include \"\(relPrefix)/generic/include/\(header)\"")
    }
    lines.append("#endif")
    try writeFile("\(targetRoot)/\(header)", contents: lines.joined(separator: "\n") + "\n")
}

// 1. Parse libelf and libbpf source lists from their upstream Makefiles.
let libelfMakeFiles = try parseMakeList(
    file: "Sources/libelf/elfutils/libelf/Makefile.am",
    variable: "libelf_a_SOURCES"
)
guard !libelfMakeFiles.isEmpty else {
    fatalError("Failed to parse libelf_a_SOURCES from Sources/libelf/elfutils/libelf/Makefile.am")
}
let libelfSources = (libelfMakeFiles.map { "elfutils/libelf/\($0)" } + ["elfutils/lib/error.c"]).sorted()

let libbpfObjs = try parseMakeList(
    file: "Sources/libbpf/libbpf/src/Makefile",
    variable: "OBJS"
)
guard !libbpfObjs.isEmpty else {
    fatalError("Failed to parse OBJS from Sources/libbpf/libbpf/src/Makefile")
}
let libbpfSources = libbpfObjs
    .filter { $0.hasSuffix(".o") }
    .map { "libbpf/src/\($0.dropLast(2)).c" }
    .sorted()

let lists = [
    formatSwiftList("libelfSources", libelfSources),
    formatSwiftList("libbpfSources", libbpfSources),
].joined(separator: "\n")

let begin = "// BEGIN sources, written by `mise run sources`\n"
let end = "// END sources\n"
var manifest = try String(contentsOfFile: "Package.swift", encoding: .utf8)
guard let start = manifest.range(of: begin), let stop = manifest.range(of: end) else {
    fatalError("Package.swift lacks the lines \(begin)and \(end)")
}
manifest.replaceSubrange(start.upperBound..<stop.lowerBound, with: lists)
try manifest.write(toFile: "Package.swift", atomically: true, encoding: .utf8)

// 2. Write forwarding headers for libbpf public headers and musl UAPI fallbacks.
let libbpfRoot = "Sources/libbpf/libbpf"
let khRoot = "Sources/libbpf/kernel-headers"
let incRoot = "Sources/libbpf/include"
let shimRoot = "Sources/libbpf/shim"

for dir in ["\(incRoot)/bpf", "\(incRoot)/linux", "\(incRoot)/asm", "\(incRoot)/asm-generic", shimRoot] {
    if fileManager.fileExists(atPath: dir) {
        try fileManager.removeItem(atPath: dir)
    }
}

let publicBpfHeaders = [
    "bpf.h",
    "btf.h",
    "libbpf.h",
    "libbpf_common.h",
    "libbpf_legacy.h",
    "libbpf_version.h",
]
for h in publicBpfHeaders {
    try writeFile("\(incRoot)/bpf/\(h)", contents: "#include \"../../libbpf/src/\(h)\"\n")
}

let publicUapiFromLibbpf = [
    "linux/bpf.h",
    "linux/bpf_common.h",
    "linux/btf.h",
    "linux/stddef.h",
]
for h in publicUapiFromLibbpf {
    try writeFile("\(incRoot)/\(h)", contents: "#include \"../../libbpf/include/uapi/\(h)\"\n")
}

// Public transitive kernel UAPI fallback headers (for Swift ClangImporter under musl).
var pubQueue = ["linux/types.h", "linux/posix_types.h"]
var pubSeen = Set(pubQueue + ["linux/stddef.h"])
var pubResolved = Set<String>()
while !pubQueue.isEmpty {
    let hdr = pubQueue.removeFirst()
    var found = false
    for arch in ["x86_64", "aarch64", "generic"] {
        let p = "\(khRoot)/\(arch)/include/\(hdr)"
        if fileManager.fileExists(atPath: p) {
            found = true
            for next in extractAngleIncludes(in: p) {
                if !pubSeen.contains(next) {
                    pubSeen.insert(next)
                    pubQueue.append(next)
                }
            }
        }
    }
    if found {
        pubResolved.insert(hdr)
    }
}
for hdr in pubResolved.sorted() {
    try writeFallbackHeader(targetRoot: incRoot, header: hdr, depthToTarget: 1, kernelHeadersRoot: khRoot)
}

// Private transitive kernel UAPI fallback headers for compiling libbpf C sources under musl.
var seen = Set<String>()
var queue: [String] = []
for file in allSourceFiles(under: "\(libbpfRoot)/src") + allSourceFiles(under: "\(libbpfRoot)/include") {
    for hdr in extractAngleIncludes(in: file) {
        if !seen.contains(hdr) {
            seen.insert(hdr)
            queue.append(hdr)
        }
    }
}

var shimResolved = Set<String>()
while !queue.isEmpty {
    let hdr = queue.removeFirst()
    if fileManager.fileExists(atPath: "\(libbpfRoot)/include/\(hdr)")
        || fileManager.fileExists(atPath: "\(libbpfRoot)/include/uapi/\(hdr)") {
        continue
    }
    var found = false
    for arch in ["x86_64", "aarch64", "generic"] {
        let p = "\(khRoot)/\(arch)/include/\(hdr)"
        if fileManager.fileExists(atPath: p) {
            found = true
            for next in extractAngleIncludes(in: p) {
                if !seen.contains(next) {
                    seen.insert(next)
                    queue.append(next)
                }
            }
        }
    }
    if found {
        shimResolved.insert(hdr)
    }
}
for hdr in shimResolved.sorted() {
    try writeFallbackHeader(targetRoot: shimRoot, header: hdr, depthToTarget: 1, kernelHeadersRoot: khRoot)
}
