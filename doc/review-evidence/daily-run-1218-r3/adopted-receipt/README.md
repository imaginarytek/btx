# Review Evidence: SwapNet adopted funding receipt re-emission without `fund_op`

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `8b2cf7221498063aa728f30efc8365ac4e1fd107` (`fix/swapnet-adopted-funded-receipt-retry`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, pytest 9.2.0, cryptography 50.0.2, SQLite 3.45.1

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression test):**
   `pytest -v contrib/swapnet/tests/test_restored_history.py -k test_adopted_funding_without_fund_op_reemits_lost_receipt_across_restart`
   - Raw output: [before.log](./before.log) (failed: `assert 0 == 1` — zero `funded` receipts emitted after restart)
2. **After (candidate `8b2cf7221498063aa728f30efc8365ac4e1fd107`):**
   `pytest -v contrib/swapnet/tests/test_restored_history.py -k test_adopted_funding_without_fund_op_reemits_lost_receipt_across_restart`
   - Raw output: [after.log](./after.log) (`1 passed, 24 deselected in 1.11s`)
3. **Controls (candidate `8b2cf7221498063aa728f30efc8365ac4e1fd107`):**
   `pytest -q contrib/swapnet/tests/test_restored_history.py contrib/swapnet/tests/test_funding_scan_and_capacity.py contrib/swapnet/tests/test_execution_v2.py`
   - Raw output: [controls.log](./controls.log) (`53 passed in 43.42s`)
