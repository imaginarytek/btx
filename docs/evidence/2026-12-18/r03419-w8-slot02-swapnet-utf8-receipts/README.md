# Wave 8 Slot 02: swapnet: preserve UTF-8 recovery receipts on stdout

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-swapnet-utf8-recovery-receipts` (`55e93d5f6aef563250b4814bed6cbe84ac7e8d78`)
- **Rescued from:** `btxchain/btx#1325` (Dec 15, 2026)
- **Files changed:** `contrib/swapnet/tests/test_daily_market_cli.py`, `contrib/swapnet/tests/test_market_cli_output.py`, `contrib/swapnet/tests/test_market_cli_reply_encoding.py`, `contrib/swapnet/tests/test_market_cli_request_encoding.py`, `contrib/swapnet/tools/btx_market.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1325` before the `0.34.18` branch-merge sweep. Ensures `btx_market.py` emits UTF-8 recovery receipts reliably across locale settings.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `f8d89770a1f263511ae71a702cd4c9eb78d91d759b7020f14235f84e87f571e8` |
| `after.log` | `b76130673707f02010a4370deb9e22d0a69461234da4a62eb6491e4610767f81` |
| `controls.log` | `8f106404bef59def66e2ba0de58a59d5d7feb7d570cc0f0cb37b1b3cd2d78c04` |
