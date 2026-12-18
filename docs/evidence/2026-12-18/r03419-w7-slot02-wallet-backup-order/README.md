# Wave 7 Slot 02: wallet: export parent wallets before their nested children

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-wallet-backup-parent-order` (`f18f968b4bd199fbcbedc9f0b5de37b52176295b`)
- **Rescued from:** `btxchain/btx#1304` (Dec 15, 2026)
- **Files changed:** `scripts/wallet_secure_backup.py`, `test/util/wallet_secure_backup_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1304` before the `0.34.18` branch-merge sweep. Ensures unencrypted directory exports process parent wallets before nested child wallets so exclusive target creation succeeds regardless of selection order.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `a4a236a322d9f490bf8cb7afd313bf04e84498328711b3bea069a6c2dc76fac3` |
| `after.log` | `30e907a9d16e840e353159c8393785798c6a8179c5f5d675ecdad62233daee86` |
| `controls.log` | `49f34c8cb189da827a58305d9dc366f51eb82ff0f505193000a8c796336fd3c9` |
