# Wave 7 Slot 04: faststart: confirm the pinned anchor before skipping a snapshot

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-faststart-pinned-anchor` (`2b8750b45fcaf09266eb14a409b2fd29283eda2b`)
- **Rescued from:** `btxchain/btx#1306` (Dec 15, 2026)
- **Files changed:** `contrib/faststart/btx-faststart.py`, `test/util/btx_faststart_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1306` before the `0.34.18` branch-merge sweep. Verifies the pinned snapshot anchor block hash/height before treating an existing chainstate as already bootstrapped.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `1d368e77fa02aca402640092b53b314544f4d8da94e3a99bc593ed72fda43ff4` |
| `after.log` | `3a7f18f814fcf7b18c6c630b346726fe77ab54a6844798330aa763446e8e5613` |
| `controls.log` | `f4148f6da637897296eef6ec5416890973d88ad45911cbd237d2f40bddb30ec4` |
