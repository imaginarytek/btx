# Review Evidence: BCP/1 `mock_signer.py` `getp2mrpubkeys` `expr_index` ordering

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `8524369929a57991aa840cfa5f357f058888a021` (`fix/bcp1-mock-signer-p2mr-expr-index`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, `unittest`

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression test):**
   `python3 -m unittest -v contrib/bcp1/test_mock_signer.py`
   - Raw output: [before.log](./before.log) (failed: `[(0, 'slh_dsa_128s', 32), (1, 'ml_dsa_44', 1312)] != [(0, 'ml_dsa_44', 1312), (1, 'slh_dsa_128s', 32)]`)
2. **After (candidate `8524369929a57991aa840cfa5f357f058888a021`):**
   `python3 -m unittest -v contrib/bcp1/test_mock_signer.py`
   - Raw output: [after.log](./after.log) (`Ran 1 test in 0.040s — OK`)
3. **Controls (candidate `8524369929a57991aa840cfa5f357f058888a021`):**
   `python3 -m unittest -v contrib/bcp1/test_mock_signer.py contrib/bcp1/test_run_certification.py`
   - Raw output: [controls.log](./controls.log) (`Ran 2 tests in 0.605s — OK`)
