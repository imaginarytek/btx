# Evidence: computenet enforce allowlist before publishing cnoffer

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `616c23b0b58175c40a5613d82820ec702b559dd9`
- Environment: Linux x86_64, standalone `src/computenet` CMake build linked against OpenSSL 3.5.0
- `before.log`: `computenet_transport_tests` on stock `src/computenet/transport.cpp` with regression test (fails with exit code 1 because unlisted cnoffer persists in shared_p2p catalog)
- `after.log`: `computenet_transport_tests` on fixed `src/computenet/transport.cpp` (passes all 57 transport checks)
- `controls.log`: full standalone `ctest --output-on-failure` (12/12 passed)
