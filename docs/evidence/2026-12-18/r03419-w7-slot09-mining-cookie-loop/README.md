# Wave 7 Slot 09: mining: keep the RPC loop running through cookie rotation

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-mining-loop-cookie-rotation` (`14301f419cec04033fcdc63e57900723f8413b00`)
- **Rescued from:** `btxchain/btx#1308` (Dec 15, 2026)
- **Files changed:** `contrib/mining/live-mining-loop.py`, `test/util/mining_rpc_cookie_restart_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1308` before the `0.34.18` branch-merge sweep. Reloads the RPC auth cookie on restart/rotation instead of aborting the live mining loop.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `6b613b2948b45ea7f7931dad50c98ebb794de747566214695296c4310c3f02b6` |
| `after.log` | `a68f7f9b93e667b91de5a95ca0e7baabfdf7b87d5f3d01169c979e773df02a09` |
| `controls.log` | `5bee8eaad2314edf1a1e9bb1d56bd760992f1f1c7953100b23daa3fb2d489518` |
