# Evidence: shared_p2p expired route and ComputeNet catalog eviction at capacity

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `f76cb61ea1a5c9d449610e17ddb7fa6cde327b02`
- Environment: Linux x86_64, OpenSSL 3.5.0
- `before.log`: `shared_p2p_core_test` on stock `src/shared_p2p/core.h` aborts (exit 134) when `LearnRoute` refuses a fresh identity after all 8,192 prior routes expired
- `after.log`: `shared_p2p_core_test` passes route eviction at 8,192 cap, ComputeNet catalog eviction at 2,048 cap, and preserved sequence high-water rejection
- `controls.log`: `contrib/shared_p2p` 4/4 CTest + `computenet_transport_tests` 54/54 checks pass
