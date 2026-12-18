# Wave 8 Slot 06: release: keep the bundle retryable after a signing failure

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-release-bundle-retry-after-sign-fail` (`d5df0355304ff21b0e997fcfc97789390a9917c9`)
- **Rescued from:** `btxchain/btx#1194` (Dec 15, 2026)
- **Files changed:** `scripts/release/collect_release_assets.py`, `test/util/release_bundle_manifest_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1194` before the `0.34.18` branch-merge sweep. Stages manifest, checksums, and signature inside the temporary staging directory before moving into the output directory so a failed signing attempt leaves the output directory empty and retryable.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `beef2164d725a871fc993c5ab85dd1826920951e47c03cefbc4947242543d910` |
| `after.log` | `ae29885e21f86bb2e9bdf795559c4eb2cb6a3d4a5d49bc21dfffe589a743d389` |
| `controls.log` | `3d4251a9096f51b034b159803633e3b0d81f7fc93e173ce7f1734c39038c085c` |
