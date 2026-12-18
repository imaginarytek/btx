# SwapNet `Claimed` log reads for adopted EVM locks without a funding receipt

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. Ubuntu 24.04 x86-64, Python 3.12.3, pytest 9.2.0, cryptography 41.0.7. Real `EVMDriver.observe()` ran against deterministic EVM JSON-RPC mocks modeling `_UNKNOWN_EVM_TX` (`eth_getTransactionReceipt -> None`) and `CLAIM_LOG_RANGE` (1,024-block) windows at mainnet height `45,000,000`.

- [Stock with the regression test](before.log): 7 existing cases passed; all 4 new adopted-lock cases failed (`preimage=None`, `eth_getLogs` never called).
- [Focused candidate](after.log): all 11 cases passed (`0.18s`), recovering recent claims (`claimed=True` and `claimed=False`), finding older claims via bounded backward paging from `tip - CLAIM_LOG_RANGE`, pinning the winning window across tip advances, wrapping at genesis, and preserving controls (absent/non-exact/conflicting locks do zero log reads; non-canonical receipts still clear `obs` and skip log reads).
- [Neighboring controls](controls.log): all 58 tests passed across 8 EVM test files (`test_evm_claim_log_paging.py`, `test_evm_bnb_profile.py`, `test_evm_check_cache.py`, `test_evm_funding_log_windows.py`, `test_evm_short_leg_stale_tip.py`, `test_evm_withdrawal_history_paging.py`, `test_adv_03418.py`, `test_funding_scan_and_capacity.py`).

Reproduce from repo root:
`PYTHONPATH=contrib/swapnet:contrib/swapnet/tests:/usr/lib/python3/dist-packages pytest contrib/swapnet/tests/test_evm_claim_log_paging.py -v`

Live Ethereum/BNB RPC endpoints, Anvil qualification lab, and `test_evm_funding_budget.py` (requires `jsonschema`) remain untested.
