# Evidence: p2p ComputeNet connection-type guard (SwapNetAllowed)

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `334dd075f137e29b0c910e2dac3fdf56ece30354`
- Environment: Linux x86_64, OpenSSL 3.5.0, exact `release-0.34.19` `bitcoin_node` CMake compile flags
- `before.log`: stock `src/net_processing.cpp:18218, 24427` ComputeNet hooks omit `SwapNetAllowed()` (exit 1)
- `after.log`: both ComputeNet hooks enforce `SwapNetAllowed()` and modified `src/net_processing.cpp` compiles cleanly (`COMPILE_OK`)
- `controls.log`: exact diff and all `SwapNetAllowed()` call sites in `src/net_processing.cpp`
