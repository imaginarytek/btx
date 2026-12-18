# Shared P2P stale `*.catalog.new` temp file recovery on load and save (Issue #1447)

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. Ubuntu 24.04 x86-64, `g++` and `clang++` (`-std=c++20 -Wall -Wextra`) against header-only `src/shared_p2p/core.h`.

- [Stock reproduction](before.log): restarting `Core::Start()` with a leftover regular `swapnet.catalog.new` left the file on disk (`stale_after_start=1`); the first `PublishVerified(Service::SwapNet, ...)` threw `catalog temporary path unavailable` and latched `storage_failed_ = true`, causing subsequent SwapNet (`swapnet_pub2=0`) and ModelNet (`modelnet_pub=0`) publishes to be refused.
- [Focused candidate](after.log): restarting swept the stale regular file (`stale_after_start=0`), persisted both SwapNet and ModelNet publishes (`swapnet_pub1=1`, `swapnet_pub2=1`, `modelnet_pub=1`), and passed `core_test.cpp` (stale temp on restart, stale temp while running, and symlink/directory/hardlink refusal controls) and `broker_test.cpp`.
- [Compiler & broker controls](controls.log): `clang++ -std=c++20 -Wall -Wextra` built and passed both `contrib/shared_p2p/tests/core_test.cpp` and `contrib/shared_p2p/tests/broker_test.cpp` with zero warnings.

Reproduce from repo root:
`g++ -std=c++20 -Isrc contrib/shared_p2p/tests/core_test.cpp -o /tmp/core_test && /tmp/core_test`

Full `btxd` regtest lab binary, Windows `#else` path, and `rpc_publishswapoffer` reporting in `contrib/swapnet/swapnet/market_application.py` remain untested.
