# Wave 8 Slot 11: atlas: retain SwapNet discovery mode during diagnostic failures

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-atlas-retain-swapnet-discovery-mode` (`eb7dbffcafa16b3e6a9a788672bf263d8de61021`)
- **Rescued from:** `btxchain/btx#1326` (Dec 15, 2026)
- **Files changed:** `gui/atlas/tests/swapnet-discovery-observation.test.mjs`, `gui/atlas/web/views/swapnet-workspace.js`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1326` before the `0.34.18` branch-merge sweep. Keeps the active SwapNet discovery mode visible when transient diagnostic RPCs fail in Atlas.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `6eef836ade235825f21c3fc902c2db75639437cbc86624b54a4f53fb7073074c` |
| `after.log` | `161a69788bfa3aac3b243ead7280b6f37ec43b8581ca29da38e60f6a2c831fc5` |
| `controls.log` | `dd712fc883b0e3d0308944ca0a9545962899991c6c3a78584a4df0883d486822` |
