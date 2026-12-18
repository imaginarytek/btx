# Review Evidence: Linux release wrapper `libssl` awk pattern fix

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `9e46c6a6d986d2e4f02ae5d5b8f1b8db2bf1ef1b` (`fix/release-linux-wrapper-libssl-check`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, POSIX `/bin/sh`, GNU `awk` (mawk/gawk), `unittest`

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression test):**
   `python3 -m unittest -v test.util.package_release_archive_test.BundlePythonRuntimeTest.test_linux_wrapper_openssl_preflight_reports_old_host_libssl`
   - Raw output: [before.log](./before.log) (failed: exit `0` / `EXEC_OK` instead of `127` — preflight silently skipped because `/libssl\\.so/` never matched `libssl.so.3`)
2. **After (candidate `9e46c6a6d986d2e4f02ae5d5b8f1b8db2bf1ef1b`):**
   `python3 -m unittest -v test.util.package_release_archive_test.BundlePythonRuntimeTest.test_linux_wrapper_openssl_preflight_reports_old_host_libssl`
   - Raw output: [after.log](./after.log) (`Ran 1 test in 0.184s — OK`; exits `127` with OpenSSL 3.5 diagnostic on `OPENSSL_3.0.0`, exits `0` on `OPENSSL_3.5.0`)
3. **Controls (candidate `9e46c6a6d986d2e4f02ae5d5b8f1b8db2bf1ef1b`):**
   `python3 -m unittest -v test/util/package_release_archive_test.py`
   - Raw output: [controls.log](./controls.log) (`Ran 62 tests in 3.249s — OK (skipped=2)`)
