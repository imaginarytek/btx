# Wave 5 Slot 2 — ModelNet `AdmitCapsule` negative-evidence revocation & unenrolled co-signer fix
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-trust-negative-evidence` (`1e703888`)
- `before.log`: Base `AdmitCapsule` negative-evidence loop did not skip revoked `FAIL` records and treated any non-policy co-signer as blocking.
- `after.log`: Targeted `revoked-evaluator-negative-result-does-not-block-admission` regression test PASS (covers unenrolled co-signer, revoked FAIL record, and historically enrolled epoch-1 evaluator).
- `controls.log`: Full `model_security` CTest suite PASS (5/5 suites, including 83/83 `security-core` subtests).
