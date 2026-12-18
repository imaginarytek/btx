# Wave 8 Slot 13: test: reject non-HTLC value in SwapNet lab balance reports

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-swapnet-lab-reject-non-htlc` (`248fa558cd6833f631c87e8ecd9a6535faf7c66c`)
- **Rescued from:** `btxchain/btx#1292` (Dec 15, 2026)
- **Files changed:** `contrib/swapnet/qualification/lab.py`, `contrib/swapnet/tests/test_qualification_lab.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1292` before the `0.34.18` branch-merge sweep. Rejects non-HTLC value in SwapNet qualification lab balance reports.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `407a2a45d9d3404dca90d85c450cc68c603f809b36e86f8c7843ccbc08c7c17f` |
| `after.log` | `5256ed99df618b93f928d1b68b23f567f4f10bf34bfe229754d7a7a85336d75f` |
| `controls.log` | `bda418296ad3a0009d0edc0165ca639bd619f4ee58907e9066cf871bfb786507` |
