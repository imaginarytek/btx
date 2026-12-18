# Wave 7 Slot 10: mining: provision payout files for nested wallets

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-mining-nested-wallet-payout` (`bc73c70a9e28989271ad3375473b996ba2c97328`)
- **Rescued from:** `btxchain/btx#1295` (Dec 15, 2026)
- **Files changed:** `contrib/mining/start-live-mining.sh`, `test/util/mining_start_wallet_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1295` before the `0.34.18` branch-merge sweep. Handles nested wallet names when provisioning mining payout files.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `ddba06403ac1c4ec9d66cf30b115f7e20c4d9a01b277696d0d14938becfc7501` |
| `after.log` | `8cad4dcd692f1094a86d9cd3095caf3434a5b6b13245b8e97f66e4327c9b48b8` |
| `controls.log` | `5cd83b8737f9e6aef2a49eeb7a84d7ee61c80bafa76a464f8b29b697b43f244e` |
