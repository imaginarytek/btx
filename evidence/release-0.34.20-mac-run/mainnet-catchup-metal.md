# Mainnet catch-up measurement at `e03d4799` (Mac Metal attempt)

No code change. No source branch. This audit did not restart a mainnet node.

The worker fetched `release-0.34.20` at `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` and ran RelWithDebInfo `btxd` with published `assumeutxo-228000` and `loadtxoutset`. Snapshot SHA-256 `45392da4550a66ccd4ed949cc0e47cb2197dbf2fd238f79367c921adf8508890`. Binary SHA-256 `eda528b3b0f56902c635128382cbdfb10ae079c33c4bda349cab6c4c52fc25e1`. Embedded commit `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`. `btxd -version` printed `v0.34.20`. `BTX_ENABLE_METAL=ON`, `WITH_MODELNET=OFF`.

| Item | Value |
|---|---|
| Snapshot load | 2026-12-31 21:34:00 Australia/Brisbane |
| Start height | 228000 |
| End height | 228000 |
| Stop sample | 2026-12-31 21:36:18 Australia/Brisbane |
| Clean shutdown | 2026-12-31 21:36:23 Australia/Brisbane |
| Elapsed | 138 s |
| Blocks advanced | 0 |
| Seconds per block | undefined |
| Peers | 5 |
| Peer tip | 322760 |
| Followed headers | 243999 |
| Background chainstate | 889 |
| Gained on tip | no |

Metal was present and requested. `btx-matmul-backend-info --backend metal` reported `active_backend=metal` on `Apple Paravirtual device` with `precompiled_metallib`. The daemon did not use Metal as the ExactReplay backend. Startup logged `metal_inadmissible_fallback_to_cpu:no_integer_tensor_path_verification_only:arch=other`. ExactReplay resolved to `provider=cpu` with `no_rc_self_qualified_device_backend` and canary `local_accelerator_failure`. After the snapshot, RPC warned that the node cannot connect block 228001 (`required_device_backend_absent`). The worker recorded this as a device-qualification stall on this paravirtual Metal GPU, not a remaining catch-up scheduling bug. No patch.

Measurement log: `mainnet-catchup-metal-measurement.log`.
