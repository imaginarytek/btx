# Wave 6 Slot 9 — Reject embedded NUL bytes in SwapNet transport frames & pass explicit lengths to Python
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-swapnet-nul-frame-rejection` (`707eaabd`)
- `before.log`: Base `Transport::Receive`/`Send` permitted embedded `\0` and `Engine::Message` passed `c_str()` with `"Lss"`.
- `after.log`: `src/swapnet/test_transport.cpp` compiled and executed (`transport: all assertions passed`, including embedded-NUL rejection).
- `controls.log`: `g++ -fsyntax-only src/swapnet/embed.cpp` with exact `compile_commands.json` flags (0 errors, 0 warnings).
