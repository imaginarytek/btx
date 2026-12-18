# SwapNet `bumpswapfee` broadcast retry after transient RPC failure or restart

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. Ubuntu 24.04 x86-64, Python 3.12.3, pytest 9.2.0, SQLite 3.45.1, cryptography 41.0.7. Real Python `Coordinator`, `Journal`, `Store`, and `fee_bump` ran with an RBF-capable in-memory ledger driver and restart (`Pair.restart`).

- [Stock with the regression test](before.log): all 4 cases failed at `fee_bump.py:37` (`FEE_CAP: Replacement must increase fee within the signed cap`), leaving the prepared replacement unbroadcast across restart and blocking ambiguous-timeout reconciliation.
- [Focused candidate](after.log): all 4 cases passed (`3.60s`), broadcasting the prepared refund/claim replacement across restart, reconciling an ambiguous timeout via `has_transaction()` without rebroadcasting, and preserving controls (initial unbroadcast op refused, `FORBIDDEN`/`REFUND_EARLY` enforced, higher fee still replaces, already-broadcast retry refused).
- [Neighboring controls](controls.log): all 95 tests passed across `test_fee_bump_broadcast_retry.py`, `test_runtime_recovery_v2.py`, `test_restored_refund_fee.py`, `test_observation_only.py`, and `test_execution_v2.py`.

Reproduce from repo root:
`PYTHONPATH=contrib/swapnet:contrib/swapnet/tests:/usr/lib/python3/dist-packages pytest contrib/swapnet/tests/test_fee_bump_broadcast_retry.py -v`

Native daemons, the `not oid` EVM initial-claim branch (`fee_bump.py:23-35`), and EVM `replace()` where `prepared.fee_atoms < requested_cap` remain untested.
