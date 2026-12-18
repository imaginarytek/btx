# Wave 8 Slot 01: swapnet: document directory RPC request schemas

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-swapnet-directory-rpc-schemas` (`41bdb6617d59cca6737f822941110c3735bfde3d`)
- **Rescued from:** `btxchain/btx#1177` (Dec 15, 2026)
- **Files changed:** `contrib/swapnet/schemas/rpc-getswapdirectory.schema.json`, `contrib/swapnet/schemas/rpc-getswappairreference.schema.json`, `contrib/swapnet/schemas/rpc-publishswapdirectory.schema.json`, `contrib/swapnet/schemas/rpc-setswappairreference.schema.json`, `contrib/swapnet/tests/test_rpc_directory_schemas.py`, `doc/swapnet/RPC_MARKET.md`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1177` before the `0.34.18` branch-merge sweep. Adds JSON request schemas and documentation for `getswapdirectory`, `getswappairreference`, `publishswapdirectory`, and `setswappairreference`.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `e6a00bcff36813569819a0acac486ce640de683048827bd12a082ca4453272d1` |
| `after.log` | `ce1c3319666df8feee92d25b0168e3d2be4d8c5f1668a820596112848581844e` |
| `controls.log` | `032d3cf83ce3355cbf4db8e152b6ea18c5624eb12560e0e6244152432d5ea6b6` |
