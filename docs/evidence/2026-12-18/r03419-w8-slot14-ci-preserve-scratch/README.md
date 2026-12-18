# Wave 8 Slot 14: ci: preserve scratch files for active platform jobs

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-ci-preserve-active-platform-scratch` (`910f2e7d470a0717355d0b6282359a94e7df5a9b`)
- **Rescued from:** `btxchain/btx#1333` (Dec 15, 2026)
- **Files changed:** `scripts/ci/run_ci_target.sh`, `test/util/ci_platform_root_cleanup_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1333` before the `0.34.18` branch-merge sweep. Avoids deleting active platform job scratch directories in `scripts/ci/run_ci_target.sh`.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `1b8ccb03660753f17bd3f688bb90338907c2922e2e8ad83c67dbaa4efd229343` |
| `after.log` | `d32137d91bdf52fe4385d1ad651eef3f0a41a2980d3100d4a69cea0e2002cb56` |
| `controls.log` | `93237a4aa2f3dd8fc0396e22360b7b5f89b6e15ff0018732c6de816bb112eb7b` |
