# Ubuntu 22.04 Linux CPU archive for `e03d4799`

No source change. No source branch.

## Published `v0.34.20` CPU archive

Asset: `btx-0.34.20-x86_64-linux-gnu.tar.gz`  
SHA-256: `711c7e123174b65b3d6655034664f17dc082d4846cb7ae27118b3d6d849ef9d9` (matches `SHA256SUMS` and the GitHub asset digest)

This audit downloaded that archive and remeasured the real ELFs:

| Binary | Highest GLIBC | Highest GLIBCXX | Highest CXXABI |
|---|---|---|---|
| `libexec/btxd.real` | `GLIBC_2.38` | `GLIBCXX_3.4.32` | `CXXABI_1.3.15` |
| `libexec/btx-cli.real` | `GLIBC_2.38` | `GLIBCXX_3.4.32` | `CXXABI_1.3.15` |

`GLIBC_2.38` on `btxd.real` is `__isoc23_strtol` / `strtoul` / `strtoll` / `strtoull` / `sscanf`. `.comment` is `GCC: (Ubuntu 15.2.0-16ubuntu1) 15.2.0`. `bin/btxd` and `bin/btx-cli` are wrappers.

The published archive still needs `GLIBC_2.38`.

## Worker 22.04 measurement

The worker built RelWithDebInfo inside an Ubuntu 22.04 userspace (glibc 2.35, GCC 11.4.0) from `e03d4799` with `WITH_MODELNET=ON`. Reported jammy-built nodes stayed at `GLIBC_2.34` / `GLIBCXX_3.4.30` / `CXXABI_1.3.13`. Reported packaged `bin/btxd -version` and `bin/btx-cli -version` printed `v0.34.20` on glibc 2.35.

Local evidence archive SHA-256 reported by the worker: `5d6eed99639ca3f0e0eff77034da4d14ae763d5f36610a7b5e211ad34a7fddda`. That 1.4G unstripped RelWithDebInfo archive was not present on this audit host, so the hash was not recomputed here.

No packaging or flag change was required. Branch `cursor/linux-glibc-235-503b` was not created.

## Remains

- GitHub `v0.34.20` still publishes the GCC 15 / `GLIBC_2.38` CPU archive.
- The 22.04 archive is local evidence only.
- CUDA archive was not rebuilt.
- A full node start / IBD on 22.04 was not run.
