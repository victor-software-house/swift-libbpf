import Testing

#if os(Linux)
#if canImport(Glibc)
import Glibc
#elseif canImport(Musl)
import Musl
#endif
import libbpf

@Test func versionMatchesUpstreamRelease() {
    #expect(libbpf_major_version() == 1)
    #expect(libbpf_minor_version() == 8)
    let version = libbpf_version_string().map { String(cString: $0) }
    #expect(version == "v1.8")
}

@Test func errorFormattingAndOpenOptionsLayout() {
    var buffer = [CChar](repeating: 0, count: 128)
    let rc = libbpf_strerror(-ENOENT, &buffer, buffer.count)
    #expect(rc == 0)
    let message = buffer.withUnsafeBufferPointer { ptr in
        String(cString: ptr.baseAddress!)
    }
    #expect(!message.isEmpty)

    var opts = bpf_object_open_opts()
    opts.sz = MemoryLayout<bpf_object_open_opts>.size
    #expect(opts.sz > 0)
}
#endif
