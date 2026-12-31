# Windows ModelNet-on node on `e03d4799`

Branch `cursor/windows-node-build-503b`. Head `6a779dee6f1f2568d6e51ca279ca6c025f560641`. Parents `09c78507f35fefaa919422eb45a6b90020bf6169` then `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`.

Bundle SHA-256 `14d94b2d725ea3acb071f764456d2be5411c43e7d21b1de4587ffe8f3b762469`. Bundle requires `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` and contains `refs/heads/cursor/windows-node-build-503b`.

Build type RelWithDebInfo. Compiler MSVC. Live Windows wrapper keeps ModelNet on unless `-WithoutModelNet` is passed. The reported command passed `-Configuration RelWithDebInfo -SkipSmokeTest -OpenSSLRoot`.

## Reported start

The worker reported that ModelNet-on `btxd.exe` linked, `btxd.exe -version` printed `BTX daemon version v0.34.20`, short regtest reached `getblockcount` `0` and `init message: Done loading`, and `btx-cli stop` ended with `Shutdown: done`. The node log recorded `model helper: spawn failed (helper spawn is not supported on this platform); monetary node continues`. RPC still answered.

This audit host is Linux. It did not re-run the Windows build or start. Pre-push `before.log`, `after.log`, and `controls.log` were not assembled.

The live tree version is `0.34.20`. `src/modelnet/supervisor.cpp` still returns `helper spawn is not supported on this platform` on Windows.

## Diff

`git diff --stat e03d4799..6a779dee`: 23 files, 432 insertions, 146 deletions.

```
cmake/SwapNet.cmake
src/compat/wide128.h
src/cryptocore/hsm.cpp
src/cryptocore/src/bridge_internal.hpp
src/cryptocore/src/win_trust.hpp
src/modelnet/capability_bytes.cpp
src/modelnet/capability_control.cpp
src/modelnet/capability_ensure.cpp
src/modelnet/capability_runtime.cpp
src/modelnet/catalog.cpp
src/modelnet/dt_mask/dt_mask.cpp
src/modelnet/dt_rl/dt_rl.cpp
src/modelnet/erasure_store.cpp
src/modelnet/hcp_engine.cpp
src/modelnet/helper.cpp
src/modelnet/native_discovery.cpp
src/modelnet/package_documents.cpp
src/modelnet/package_execute.cpp
src/modelnet/source_registry.cpp
src/modelnet/store.cpp
src/modelnet/win_posix_io.h
src/shared_p2p/core.h
src/swapnet/private_router.cpp
```

The change is MSVC portability: wide128 compound assignment, Win32 `DELETE`/`min`/`max` macros, POSIX file and socket names, and a new `src/modelnet/win_posix_io.h`. Consensus, issuance, and wallet spend files are untouched. Leak scan of the diff and commit messages found no tokens.

`src/shared_p2p/core.h` is also edited by open pull request 1791 and by the 0.34.20 candidate. The candidate does not lock its own files. The 1791 overlap is a later merge-order note.

## Still fails

The documented all-target wrapper still exits 1 because it also compiles `btx-modelnet-crypto`. On this branch `src/cryptocore/src/modelnet_tool.cpp` still calls `directory(target.parent_path(), false)` while the Windows `directory` helper takes three arguments, and `mkdirat` is given a `wchar_t` filename. That tool is not required for the reported `btxd.exe` link, `-version`, or short regtest start.

Helper spawn remains unsupported on Windows. The monetary node continues without the helper.
