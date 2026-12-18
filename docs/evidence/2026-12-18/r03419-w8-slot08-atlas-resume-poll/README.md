# Wave 8 Slot 08: atlas: resume polling after a declined node replacement

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-atlas-resume-poll-declined-switch` (`167832d1156109ac77603929134a278235ea5133`)
- **Rescued from:** `btxchain/btx#1191` (Dec 15, 2026)
- **Files changed:** `gui/atlas/tests/connection-switch.test.mjs`, `gui/atlas/web/app.js`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1191` before the `0.34.18` branch-merge sweep. Resumes polling after a user declines replacing the connected node in Atlas.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `405f4d70ff93c5d7ad37355ab46dd5a6490f3f42dc5b2f65cde6215d1c00eb4b` |
| `after.log` | `01ac3ba0185000d7967e140885cecbea6115d991cdf043a42ec4800441b8ad6d` |
| `controls.log` | `eb3b3221343e55f3cc10a7da6421a2b1c7e8e12ee6f3119f9ca578b2f2b9a5ca` |
