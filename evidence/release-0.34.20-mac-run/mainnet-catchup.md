# Mainnet catch-up measurement at `e03d4799` (Ubuntu CPU)

No code change. No source branch. This audit did not restart a mainnet node.

The worker fetched `release-0.34.20` at `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` and ran RelWithDebInfo `btxd` with published `assumeutxo-228000` and `loadtxoutset`. Snapshot SHA-256 `45392da4550a66ccd4ed949cc0e47cb2197dbf2fd238f79367c921adf8508890`. Binary SHA-256 `297777d0de5377f36a109db5a27b7e778311f59bb5b43b09868df0650384490f`. `btxd -version` printed `v0.34.20`. `WITH_MODELNET=OFF`. Host had no GPU.

| Item | Value |
|---|---|
| Snapshot load | 2026-12-31 20:56:01 Australia/Brisbane |
| Start height | 228000 |
| End height | 228000 |
| Stop | 2026-12-31 21:01:48 Australia/Brisbane |
| Elapsed | 347 s |
| Blocks advanced | 0 |
| Seconds per block | undefined |
| Peers | 12 |
| Peer tip | 322731 |
| Followed headers | 243999 |
| Background chainstate | 468 |
| Gained on tip | no |

Startup logged `MatMul RC DEGRADED START` with `provider=cpu` and `no_rc_self_qualified_device_backend`. After the snapshot, RPC warned that the node cannot connect block 228001 (`required_device_backend_absent`). The log repeated `ExactReplay: local execution failed` for height 228001. The worker recorded this as the CPU-only consensus stall, not a remaining catch-up scheduling bug. No patch.

Measurement log: `mainnet-catchup-measurement.log`.
