# Wave 8 Slot 05: release: resolve generated snapshot outputs from the caller

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-release-caller-snapshot-outputs` (`311c973218b2812f862e1e2bdd0303725716743e`)
- **Rescued from:** `btxchain/btx#1180` (Dec 15, 2026)
- **Files changed:** `scripts/release/cut_release.py`, `test/util/cut_release_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1180` before the `0.34.18` branch-merge sweep. Resolves snapshot outputs relative to the caller working directory in `scripts/release/cut_release.py`.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `57ab892501757439008a0f06c05c751e32a761b9dd9fdb19b7189e0962ca20b9` |
| `after.log` | `3f19c357cd952e67455f6c35cf79df74ef386d4b9bd34d0bb30ed6dceda75036` |
| `controls.log` | `fe6419371a0ab788f334223964e238837c3218793cb21c2689e6ed0eeeed10d1` |
