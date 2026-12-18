# Wave 7 Slot 07: modelnet: honor the configured SafeTensors deadline

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-modelnet-safetensors-timeout` (`7e32ac2b703b320ba3a7854ae61d79a15202fd86`)
- **Rescued from:** `btxchain/btx#1386` (Dec 15, 2026)
- **Files changed:** `doc/modelnet/generate.md`, `src/modelnet/helper.cpp`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1386` before the `0.34.18` branch-merge sweep. Ensures `src/modelnet/helper.cpp` honors the configured SafeTensors deadline and documents it in `doc/modelnet/generate.md`.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `af7c0093d67138f30fb8255baa7fdf45975c36cd069e5d5b537c01788212d915` |
| `after.log` | `56a32f56d170abc9eb99de151e44a744a788aece2a6a88b0ea84dbdac973a944` |
| `controls.log` | `103a841f4e68250bb03d32a50ce4dff255ae031626fb6f9a198abdc7fc8077eb` |
