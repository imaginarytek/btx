# Review Evidence: FastStart local `--snapshot-asset-base` directory to `file://` URI

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `28aec6ca400bb5fba2167218ce3f1f6ac63dbf07` (`fix/faststart-local-snapshot-asset-base`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, `unittest`

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression test):**
   `PYTHONPATH=test/util python3 -m unittest -v btx_faststart_test.BTXFaststartTest.test_local_snapshot_asset_base_resolves_to_downloadable_file_uri`
   - Raw output: [before.log](./before.log) (failed: `ValueError: unknown url type: '/tmp/.../bundle/snapshot.dat'`)
2. **After (candidate `28aec6ca400bb5fba2167218ce3f1f6ac63dbf07`):**
   `PYTHONPATH=test/util python3 -m unittest -v btx_faststart_test.BTXFaststartTest.test_local_snapshot_asset_base_resolves_to_downloadable_file_uri`
   - Raw output: [after.log](./after.log) (`Ran 1 test in 0.069s — OK`)
3. **Controls (candidate `28aec6ca400bb5fba2167218ce3f1f6ac63dbf07`):**
   `python3 test/util/btx_faststart_test.py -v`
   - Raw output: [controls.log](./controls.log) (`Ran 29 tests — OK`)
