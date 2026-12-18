# Wave 7 Slot 13: modelnet: launch a source-built helper with its OpenSSL prefix

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-modelnet-run-modeld-openssl` (`64769b80b4de48848f6fedb3291816783156c678`)
- **Rescued from:** `btxchain/btx#1305` (Dec 15, 2026)
- **Files changed:** `contrib/modelnet/run-modeld.sh`, `doc/build-unix.md`, `doc/modelnet/howto.md`, `test/util/modelnet_run_modeld_test.py`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1305` before the `0.34.18` branch-merge sweep. Propagates the source-built OpenSSL library prefix when launching the ModelNet helper via `run-modeld.sh`.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `cf15f68dd1267d96a30872b81b514c31018d5f1537b4fbbd0cbc16175cb04f36` |
| `after.log` | `5fec08df1fc0f68dca9eead657c0e4bc92fbfa7bbdd13b024887c0f0c3cc31d4` |
| `controls.log` | `e2e77922882c59853fc7a55f9b8959687c82603db548e87046fc7b65b5f629ba` |
