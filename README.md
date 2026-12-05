# swift-libbpf

[libbpf](https://github.com/libbpf/libbpf) and [elfutils](https://sourceware.org/elfutils/) `libelf` as a Swift package for Linux, targeting both glibc and the Swift Static Linux SDK (musl on `x86_64` and `aarch64`).

The repository contains no upstream source.
`libbpf`, `elfutils`, and Linux kernel UAPI headers are git submodules pinned to upstream release tags under `Sources/`.
`Package.swift` compiles `libelf` and `libbpf` directly with Clang, and links zlib (`-lz`).
SwiftPM checks out the submodules with the package.

## Static Linux SDK support

The Swift Static Linux SDK ships musl, `zlib.h`, `libz.a`, and `elf.h`, without the full Linux kernel UAPI header tree.
`Sources/libbpf/shim/` and `Sources/libbpf/include/` provide `#if __has_include_next(...)` fallback wrappers backed by the `kernel-headers` submodule.
On glibc Linux, `#include_next` resolves the system kernel UAPI headers.
On the Static Linux SDK, the wrappers fall back to `kernel-headers` for `x86_64` and `aarch64`.

## Use

This package targets Linux only.
Cross-platform packages must guard the target dependency with `condition: .when(platforms: [.linux])` so non-Linux builds do not compile `libelf` or `libbpf`.

```swift
dependencies: [
    .package(url: "https://github.com/victor-software-house/swift-libbpf.git", exact: "0.0.1"),
],
targets: [
    .target(name: "MyTarget", dependencies: [
        .product(name: "libbpf", package: "swift-libbpf", condition: .when(platforms: [.linux])),
    ]),
]
```

| Module | Interface |
|:--|:--|
| `libbpf` | `bpf/libbpf.h`, `bpf/bpf.h`, `bpf/btf.h`, `bpf/libbpf_common.h`, `bpf/libbpf_legacy.h`, `bpf/libbpf_version.h` |

## Versions

Each release of this package pins one release of `libbpf`, `elfutils`, and Linux UAPI `kernel-headers`.

| Package | libbpf | elfutils | kernel-headers |
|:--|:--|:--|:--|
| 0.0.1 | v1.8.0 | elfutils-0.191 | v6.12.77 |

## Licence

`libbpf` is dual-licensed under LGPL-2.1 and BSD-2-Clause.
`elfutils` `libelf` is dual-licensed under LGPL-3.0-or-later and GPL-2.0-or-later.
`kernel-headers` contains Linux UAPI headers under GPL-2.0 WITH Linux-syscall-note.
The packaging in this repository is MIT; see `LICENSE`.
