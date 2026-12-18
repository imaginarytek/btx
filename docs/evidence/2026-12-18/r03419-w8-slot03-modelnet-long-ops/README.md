# Wave 8 Slot 03: modelnet: wait for local artifact operations to return

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-modelnet-wait-long-artifact-ops` (`ca2d7cf7fac6800a66451d9f0ca59e295179afd0`)
- **Rescued from:** `btxchain/btx#1312` (Dec 15, 2026)
- **Files changed:** `contrib/modelnet/btx-model`, `test/util/modelnet_cli_long_artifact_ops_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1312` before the `0.34.18` branch-merge sweep. Raises timeouts / waits for long-running local artifact commands in `contrib/modelnet/btx-model`.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `0797a9d07a7bc7d8cc75f2d5e35253413259ca8a8beff767aaff06b35e53c840` |
| `after.log` | `41da327bc6d2607b74fd1821e72690d539d29430eee87ca370c7a5e14ff6277d` |
| `controls.log` | `58dc9cfd0b8418c4563323a786b711de88d03fde2da751b00d5b40c10006d9a8` |
