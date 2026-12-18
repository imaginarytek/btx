# Wave 7 Slot 11: mining: keep the supervisor record when stop cannot be confirmed

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-mining-stop-keep-supervisor` (`e4d9331a8cdbd7356d70ea38ab360b08df6c4df0`)
- **Rescued from:** `btxchain/btx#1328` (Dec 15, 2026)
- **Files changed:** `contrib/mining/stop-live-mining.sh`, `test/util/mining_stop_receipt_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1328` before the `0.34.18` branch-merge sweep. Retains the supervisor PID/receipt record if process termination cannot be confirmed.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `c77271807887083883149832ace990c8252833fb790a00c014e186acfffa8e71` |
| `after.log` | `0a19d315b6ba430ee798b4aa71bce327bd56275edb027770b7034852153819b2` |
| `controls.log` | `599f81cfa5da3c46565240c9d164d7cd8d6506df210239b87baa8d9bf3d44ffb` |
