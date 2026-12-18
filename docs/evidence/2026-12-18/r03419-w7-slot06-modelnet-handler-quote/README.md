# Wave 7 Slot 06: modelnet: quote custom desktop handler paths

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-modelnet-quote-handler-paths` (`4cf9173d71dfa962c3a0502173839a05c981a899`)
- **Rescued from:** `btxchain/btx#1378` (Dec 15, 2026)
- **Files changed:** `contrib/modelnet/install-os-handler.sh`, `contrib/modelnet/test_os_handler_exec.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1378` before the `0.34.18` branch-merge sweep. Properly quotes/escapes custom desktop handler executable paths containing apostrophes, backslashes, or `%` literals.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `82615babedff3de39651e0be6268a5bb94d18d319e136c7b3f829e4a2e542e3d` |
| `after.log` | `37fc2e49f8fc53b11be58425b1456bdf3ec9adc57525c4a22d74b02bcbfc5e1e` |
| `controls.log` | `c4a66ce108284a977be4a1d022c302bc0a428f72bc030d10e4b2ed7b39c5626f` |
