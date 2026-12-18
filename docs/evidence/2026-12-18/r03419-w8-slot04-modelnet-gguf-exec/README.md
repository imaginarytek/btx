# Wave 8 Slot 04: modelnet: start the configured local GGUF executable

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-modelnet-configured-gguf-exec` (`92d0a6e361b924fa3a10a76a241d291679321e58`)
- **Rescued from:** `btxchain/btx#1390` (Dec 15, 2026)
- **Files changed:** `contrib/modelnet/generate_local.py`, `contrib/modelnet/test_generate_local.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1390` before the `0.34.18` branch-merge sweep. Ensures `generate_local.py` invokes the configured GGUF executable path properly.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `23e09a05156351f3b3147a8dbd2ca5ecffc19c478a304cb6b7fe9490454a04f3` |
| `after.log` | `ecaa7ad416e1845b0ea78df6db5ee7a890168edf4d2cf81a88b1dace710a790e` |
| `controls.log` | `df57022ba3a06bd7ae75ff68e970bcaf75ede3027baf9686ca563775aa6a8936` |
