# Wave 8 Slot 07: release: require the CLI launcher in the archive gate

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-release-archive-gate-cli-launcher` (`d2a2ad1444c45dde4e83d7a9aea7944e6c1910d5`)
- **Rescued from:** `btxchain/btx#1311` (Dec 15, 2026)
- **Files changed:** `scripts/release/verify_release_btxd.py`, `test/util/verify_release_btxd_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1311` before the `0.34.18` branch-merge sweep. Ensures `verify_release_btxd.py` enforces presence of the CLI launcher in release archives.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `e7e82399c8d262719b4c3dd87430a4c234ecf5159e00522ab8c59530ed89b7f7` |
| `after.log` | `a2ea61d079ef714ba378b2c0ba987eb8dad89456056bcd53a010af0948640539` |
| `controls.log` | `935ea5baee0883ed7670f4366fac573b443084e1c025e2c4bcc32158ec4e92f9` |
