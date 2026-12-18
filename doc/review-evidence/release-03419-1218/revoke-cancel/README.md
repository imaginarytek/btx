# Evidence: computenet cancel active workers on revoke, drain, and monitor fence

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `7933879b62c6f7a70a62d07eebbbd057b0d9dc67`
- Environment: Linux x86_64, standalone `src/computenet` CMake build linked against OpenSSL 3.5.0
- `before.log`: `computenet_service_tests btx-computed` on stock `src/computenet/service.cpp` with regression test (fails with exit code 1 on OWNER_DRAIN)
- `after.log`: `computenet_service_tests btx-computed` on fixed `src/computenet/service.cpp` (passes native suite + OWNER_DRAIN + Kind::Revoke worker cancel & no-RESULT checks)
- `controls.log`: full standalone `ctest --output-on-failure` (12/12 passed)
