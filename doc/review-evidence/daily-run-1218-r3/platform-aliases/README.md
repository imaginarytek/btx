# Review Evidence: `cut_local_release` operator platform alias normalization

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `9f796ea26c6eaa8706c2c53c588c99e7a903bbda` (`fix/release-cut-local-platform-aliases`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, `unittest`

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression test):**
   `python3 -m unittest -v test.util.cut_local_release_test.CutLocalReleaseTest.test_platform_aliases_match_collector_and_reject_alias_duplicates`
   - Raw output: [before.log](./before.log) (failed: `ValueError: Missing required platform assets: linux-x86_64-cpu, linux-x86_64-cuda, macos-arm64-metal`)
2. **After (candidate `9f796ea26c6eaa8706c2c53c588c99e7a903bbda`):**
   `python3 -m unittest -v test.util.cut_local_release_test.CutLocalReleaseTest.test_platform_aliases_match_collector_and_reject_alias_duplicates`
   - Raw output: [after.log](./after.log) (`Ran 1 test in 0.016s — OK`)
3. **Controls (candidate `9f796ea26c6eaa8706c2c53c588c99e7a903bbda`):**
   `python3 -m unittest -v test/util/cut_local_release_test.py && python3 -m unittest -v test/util/cut_release_test.py`
   - Raw output: [controls.log](./controls.log) (`Ran 8 tests in 1.796s — OK` + `Ran 7 tests in 0.053s — OK`, 15/15 passed, 0 skipped)
