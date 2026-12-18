# Wave 6 Slot 8 — Enforce `kPerGroup` on `DirectoryCandidates::Admit` re-admission
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-swapnet-dir-candidates-group-cap` (`bd37d641`)
- `before.log`: Base `Admit()` overwrote `dest_group`/`source_group` on existing pending endpoints without checking `kPerGroup`.
- `after.log`: `g++ -std=c++20 -Wall -Wextra -Werror` compile + run `directory_candidates_test` PASS.
- `controls.log`: Minimal diff against `e59c722714`.
