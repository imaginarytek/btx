# Wave 7 Slot 08: linearize: keep single-file exports intact across months

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-linearize-single-file-months` (`ad83d3002913c8276e56fc20ed2da20a65df752f`)
- **Rescued from:** `btxchain/btx#1332` (Dec 15, 2026)
- **Files changed:** `contrib/linearize/README.md`, `contrib/linearize/linearize-data.py`, `contrib/linearize/test_linearize_data.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1332` before the `0.34.18` branch-merge sweep. Prevents single-file linearization exports from being split/corrupted across month boundaries.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `5a5b76f0f54b1cbd2f60aa5f2997c6fb7c5aec3b9f5cbaf551ec2d4a937a2c56` |
| `after.log` | `ad485835f7beace8affd245d6be5bb19a848e26bd4dd43ed8728be17f54b60ff` |
| `controls.log` | `8f6cee226cc6ebc94ba715dbe345e6bbc7fb5e97655492cc415373c620d077fc` |
