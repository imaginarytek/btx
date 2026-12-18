# Review Evidence: SwapNet cross-network receipt binding in `verify_receipt`

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `f1beef1f78d5a34d843e26aa520348455e4083c7` (`fix/swapnet-receipt-cross-network-binding`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, pytest 9.2.0, cryptography 50.0.2, SQLite 3.45.1

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression test):**
   `pytest -v tests/test_market_receipt_reobservation.py -k test_verify_receipt_rejects_cross_network_quote_and_agreement`
   - Raw output: [before.log](./before.log) (failed: `DID NOT RAISE SwapError` — accepted foreign-chain quote + agreement)
2. **After (candidate `f1beef1f78d5a34d843e26aa520348455e4083c7`):**
   `pytest -v tests/test_market_receipt_reobservation.py -k test_verify_receipt_rejects_cross_network_quote_and_agreement`
   - Raw output: [after.log](./after.log) (`1 passed, 3 deselected in 1.38s`)
3. **Controls (candidate `f1beef1f78d5a34d843e26aa520348455e4083c7`):**
   `pytest -q tests/test_market_receipt_reobservation.py tests/test_receipt_historical_evidence.py tests/test_market_application.py`
   - Raw output: [controls.log](./controls.log) (`28 passed in 27.77s`)
