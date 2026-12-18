# SwapNet UTXO funding fee reserve before locking wallet UTXOs

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. Ubuntu 24.04 x86-64, Python 3.12.16, pytest 9.2.0, cryptography 50.0.2, SQLite 3.45.1. Real `Coordinator`, `Journal`, `Store`, `Authority`, and `UTXODriver` ran with deterministic RPC/wallet doubles.

- [Stock with the regression test](before.log): exact-cap control passed; both over-cap cases (`funding=5500 + refund=5000 > max_local_fee=10000`) failed because `UTXODriver.prepare_funding` locked wallet UTXOs and persisted `coinlocks`/`sn_operations` before `Coordinator._prepare` raised `FEE_CAP`, wedging unfunded cancel and grant-expiry closeout.
- [Focused candidate](after.log): all 3 cases passed (`2.01s`), refusing combined over-cap fees with zero `lockunspent` calls, zero `coinlocks` rows, and zero `sn_operations` rows so owner cancel and grant-expiry closeout release held mandate budget cleanly.
- [Neighboring controls](controls.log): all 74 tests passed across `test_utxo_funding_fee_reserve.py`, `test_psbt_version.py`, `test_driver_rpc_failures.py`, `test_funding_scan_and_capacity.py`, and `test_restored_refund_fee.py`.

Reproduce from repo root:
`PYTHONPATH=contrib/swapnet:contrib/swapnet/tests pytest contrib/swapnet/tests/test_utxo_funding_fee_reserve.py -v`

Live `btxd`/`bitcoind` RPC daemons remain untested.
