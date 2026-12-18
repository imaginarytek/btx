# Evidence: commercial RPC envelope verification and owner auth

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `69f5d9862ef54b0b88e9049d1155d2f8ea01ef93`
- Environment: Linux x86_64, OpenSSL 3.5.0, standalone `src/computenet` CMake build + `bitcoin_node` TU compile flags
- `before.log`: stock `DecodeEnvelope()` accepts forged all-zero 4,627-byte `ReputationStatement` (fails exit 1)
- `after.log`: modified `src/computenet/node.cpp` and `src/rpc/commercial.cpp` compile cleanly (`COMPILE_OK`) + `CryptoContext::Verify` rejects forged zero-byte signature, malformed DER, wrong genesis, and expired envelope while accepting genuine ML-DSA-87
- `controls.log`: full standalone ComputeNet CTest passes 12/12
