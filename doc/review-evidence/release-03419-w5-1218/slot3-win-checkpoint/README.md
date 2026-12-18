# Wave 5 Slot 3 — CryptoCore Windows `EnrollmentCheckpoint::accept` anti-rollback & anti-equivocation
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-win-enrollment-checkpoint` (`e7085639`)
- `before.log`: Base Windows `#if defined(_WIN32)` `EnrollmentCheckpoint::accept` unconditionally overwrote the state file without locking, authority check, anti-rollback, or anti-equivocation.
- `after.log`: Shared `checkpoint_validate_transition` + `cryptocore_enrollment_state_tests` PASS (`enrollment state checks: 34`).
- `controls.log`: Diff stat & CMake build verification for `cryptocore_enrollment_state_tests`.
