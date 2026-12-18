# Review Evidence: Case-insensitive Windows DLL sibling checks on Linux hosts

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `1bf7828f64483a82a506491a05c92cfbe985f0d4` (`fix/release-windows-runtime-case-insensitive-dlls`)
- **Environment:** Ubuntu 24.04 x86-64 (case-sensitive ext4/overlayfs), Python 3.12.16, `unittest`

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression tests):**
   `PYTHONPATH=test/util python3 -m unittest -v bundle_windows_python_runtime_test.RuntimeTest.test_case_insensitive_dll_imports_deduplicate_and_detect_conflicts bundle_windows_python_runtime_test.RuntimeTest.test_case_insensitive_conflicting_nested_dll_refused`
   - Raw output: [before.log](./before.log) (failed 2/2: duplicate `['PYTHON312.DLL', 'python312.dll']` emitted in `bin/`, and `Conflicting runtime dependency` bypassed)
2. **After (candidate `1bf7828f64483a82a506491a05c92cfbe985f0d4`):**
   `PYTHONPATH=test/util python3 -m unittest -v bundle_windows_python_runtime_test.RuntimeTest.test_case_insensitive_dll_imports_deduplicate_and_detect_conflicts bundle_windows_python_runtime_test.RuntimeTest.test_case_insensitive_conflicting_nested_dll_refused`
   - Raw output: [after.log](./after.log) (`Ran 2 tests in 0.025s — OK`)
3. **Controls (candidate `1bf7828f64483a82a506491a05c92cfbe985f0d4`):**
   `python3 test/util/bundle_windows_python_runtime_test.py -v && python3 test/util/verify_release_btxd_test.py -v`
   - Raw output: [controls.log](./controls.log) (`Ran 15 tests in 0.143s — OK` + `Ran 59 tests in 8.600s — OK (skipped=4)`)
