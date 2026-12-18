# Wave 7 Slot 12: build: read frozen SwapNet sources as UTF-8

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-swapnet-frozen-utf8` (`61433ea04a2503ddaf8ab321af1cd542099cee4b`)
- **Rescued from:** `btxchain/btx#1329` (Dec 15, 2026)
- **Files changed:** `contrib/swapnet/generate_embedded.py`, `contrib/swapnet/tests/test_generate_embedded.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1329` before the `0.34.18` branch-merge sweep. Reads frozen SwapNet source bundles explicitly as UTF-8 regardless of host locale/Python UTF-8 mode.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `82dfca2464d6720a9c36df7cfa85e03b9ed6bec4975e2ea328530cf2374d9952` |
| `after.log` | `33e60df8cff8f07c3daee47f5c1b51266745ffec2233cce7250debdc220c3758` |
| `controls.log` | `156ddeafffd1590286169a0461b3eed61b9ac5ce7b7182fcb62a346bbe7456df` |
