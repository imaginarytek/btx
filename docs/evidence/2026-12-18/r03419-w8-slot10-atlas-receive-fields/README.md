# Wave 8 Slot 10: atlas: keep receive request fields from the submit click

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-atlas-keep-receive-request-fields` (`e5c41ba42921eb8e2a090c3578f68890bfb0bf0a`)
- **Rescued from:** `btxchain/btx#1368` (Dec 15, 2026)
- **Files changed:** `gui/atlas/tests/wallet-receive-request.test.mjs`, `gui/atlas/web/views/wallet.js`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1368` before the `0.34.18` branch-merge sweep. Preserves the receive request form fields submitted when clicking generate in Atlas wallet view.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `71f41921a0ac12497f88539a9d318350177c49d596ab354fefcf5c5cc1fe0393` |
| `after.log` | `eb3b0bcc1001c0e05fee215a058cdf2dbbeffa1030edfa5d0b90ced2c9cbd79c` |
| `controls.log` | `83a8702648583ab6fd0ea42eac2c795c2416c7b49bb9cf4ff7de27b93ec3fc29` |
