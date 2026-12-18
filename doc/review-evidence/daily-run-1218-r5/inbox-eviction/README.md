# Review Evidence: SwapNet `Journal.seen` broadcast eviction guard

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `67c5c4e2cdcc0f2f02f28f11ab97a2d40dc628b8` (`fix/swapnet-inbox-broadcast-eviction-guard`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, pytest 9.2.0, cryptography 50.0.2, SQLite 3.45.1

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression test):**
   `pytest -v tests/test_inbox_commit_recovery.py -k test_directed_rows_are_not_evicted_by_broadcasts`
   - Raw output: [before.log](./before.log) (failed: `DID NOT RAISE SwapError` — broadcast evicted unexpired directed replay row)
2. **After (candidate `67c5c4e2cdcc0f2f02f28f11ab97a2d40dc628b8`):**
   `pytest -v tests/test_inbox_commit_recovery.py -k test_directed_rows_are_not_evicted_by_broadcasts`
   - Raw output: [after.log](./after.log) (`1 passed, 21 deselected in 0.73s`)
3. **Controls (candidate `67c5c4e2cdcc0f2f02f28f11ab97a2d40dc628b8`):**
   `pytest -q tests/test_inbox_commit_recovery.py tests/test_adv_03418.py tests/test_journal_reader_completeness.py`
   - Raw output: [controls.log](./controls.log) (`46 passed in 42.96s`)
