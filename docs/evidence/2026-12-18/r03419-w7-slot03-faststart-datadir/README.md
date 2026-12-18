# Wave 7 Slot 03: faststart: preserve the data directory during forced replacement

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-faststart-preserve-datadir` (`dda363eeec44e9dda7a65d896dcbf15bd872ead1`)
- **Rescued from:** `btxchain/btx#1193` (Dec 15, 2026)
- **Files changed:** `contrib/faststart/btx-agent-setup.py`, `test/util/btx_agent_setup_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1193` before the `0.34.18` branch-merge sweep. Rejects forced replacement when the configured data directory overlaps the install directory so existing chain/wallet data cannot be wiped. Note: test suite run with `-W ignore::DeprecationWarning` because Python 3.12 emits an unrelated `tarfile.extractall` warning on stderr.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `1fc845117c3b5e75612729863db8afab7c6770e62499be42c45e5daab9858d33` |
| `after.log` | `800377d4fc4a01e4428a1bae19163a969b2dfec76dbab529ad4b4601b541f956` |
| `controls.log` | `8b725a7cba1dd3c647711bc0ce510287a9c1e1d7df32b850de4b1bd21cce133f` |
