# Wave 7 Slot 05: mining: verify a copied legacy wallet backup in place

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-mining-verify-legacy-backup` (`11a83005c885fef2574562b3c828f2bee5daffbc`)
- **Rescued from:** `btxchain/btx#1327` (Dec 15, 2026)
- **Files changed:** `contrib/mining/backup-wallet.sh`, `test/util/mining_backup_wallet_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1327` before the `0.34.18` branch-merge sweep. Verifies copied legacy wallet backups in place rather than trusting an unchecked copy.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `1dd0a7e8cea59cbfa9757c904ef09dcbacd9a36898d19ab1106cdbc0bc221c34` |
| `after.log` | `b9d992aa400a9ba7e8a471b7dc4b78c86f14f2e9120b4aa276f615b201673dff` |
| `controls.log` | `2e09ea9a3d82d60a4af738e39529eaf19f18c9860b25e076d6f688362bfcfcaa` |
