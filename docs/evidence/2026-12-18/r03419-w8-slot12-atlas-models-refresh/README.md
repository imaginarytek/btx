# Wave 8 Slot 12: atlas: refresh local generation readiness while Models is open

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-atlas-refresh-local-gen-readiness` (`0cb803abcf5e8bc9045534e708978eb466279f8e`)
- **Rescued from:** `btxchain/btx#1375` (Dec 15, 2026)
- **Files changed:** `gui/atlas/tests/model-host-profile-observation.test.mjs`, `gui/atlas/web/views/models.js`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1375` before the `0.34.18` branch-merge sweep. Keeps local generation host-profile readiness updated while the Atlas Models view stays open.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `4a504547bb83ec5c6073e99a406be226a05c4e59cb147ad2c820394eb1e67032` |
| `after.log` | `ae2dd66792f24fe66a104bb1cac6703b654370b35852279b8d97776eb16949a7` |
| `controls.log` | `67be43870c052d5e885aa633b7f122b5fc50daf1a7682e8947943f61a7a1cb28` |
