# Wave 5 Slot 4 — ComputeNet Ledger advisory sub-quota, owner/safety headroom, and backdated usage expiry
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-computenet-ledger-dos-expiry` (`72c8edd3`)
- `before.log`: Base `ledger.cpp` allowed unanchored/unbounded advisory records to exhaust `max_records`/`max_journal_bytes` and did not bound `Usage` against `now_ms <= l.mandate_expires_ms`.
- `after.log`: `computenet_core` PASS (37/37 including `advisory_quota_and_owner_safety_headroom` & `backdated_usage_cannot_bypass_mandate_expiry`).
- `controls.log`: Full ComputeNet CTest suite PASS (12/12).
