# swift-libbpf: agent guidance

This repository packages upstream `libbpf`, `elfutils` (`libelf`), and musl-compatible Linux UAPI headers for SwiftPM.
`README.md` describes the layout, the Static Linux SDK header wrappers, and the version table.

## Rules

- Never copy upstream source into this repository.
  `libbpf`, `elfutils`, and `kernel-headers` are shallow git submodules pinned to upstream release tags.
- `Package.swift` reads no files.
  SwiftPM reads a dependency's manifest from git without its submodules, so a manifest that lists directories builds locally and fails for consumers.
  Its source lists are literals that `mise run sources` writes from the submodules; `mise run check:sources` (part of `mise run check`) fails when they differ.
- Move a submodule only to an upstream release tag, never to a branch head, then run `mise run sources`.
- Never use `unsafeFlags` in `Package.swift`: SwiftPM rejects versioned package dependencies that pass `unsafeFlags`.
- Keep the package free of Swift wrapper code.
  The tests only prove the package links and exposes `libbpf` version and error APIs.
- Each release pins one release of `libbpf`, `elfutils`, and `kernel-headers`: add a row to the README version table and tag the merged commit.
  Bump the patch for new upstream releases, and the minor when the package's own interface breaks.
- CI builds and tests the package on Linux (`ubuntu-26.04`) on GitHub-hosted runners on every pull request and merge group.
