# Evidence: commercial book allowlist persistence guard

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `7cfb190a7ea56d2f3b58eff1d377b4dce20a853d`
- Environment: Linux x86_64, standalone `src/computenet` CMake build linked against OpenSSL 3.5.0
- `before.log`: `computenet_commercial_book_tests` on stock `src/commercial/book.cpp` with regression test (fails with exit code 1)
- `after.log`: `computenet_commercial_book_tests` on fixed `src/commercial/book.cpp` (passes 2/2)
- `controls.log`: full standalone `ctest --output-on-failure` (12/12 passed)
