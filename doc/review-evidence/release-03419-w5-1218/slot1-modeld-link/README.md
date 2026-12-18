# Wave 5 Slot 1 — Link `commercial/book.cpp` into `bitcoin_common` for `btx-modeld`
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-modeld-commercial-link` (`44f22ce2`)
- `before.log`: Base `src/CMakeLists.txt` lacks `commercial/book.cpp` while `upload_admission.cpp.o` has 5 undefined `btx::commercial::*` references.
- `after.log`: `nm` symbol proof that `bitcoin_common`'s `commercial/book.cpp.o` defines all 5 symbols and `build.ninja` links `libbitcoin_common.a` into `bin/btx-modeld` with zero duplicate copies.
- `controls.log`: Standalone ComputeNet `computenet_commercial_book` CTest PASS.
