# SwapNet encrypted export after an audit write failure

On BTX release-0.34.18 at 7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a, recovery export writes an encrypted backup before recording its digest in SQLite. If the audit transaction fails, the caller receives an error and the generated backup remains in the backups directory without an export receipt.

The candidate holds the existing store lock across the filename check, publication and audit. It refuses an occupied output name before writing or recording another export. If the audit fails with a SQLite error, it removes the generated file and raises that error. If unlink fails, the audit error stays primary and the cleanup error is chained. In that case the file may remain.

The fixture takes a real encrypted backup and injects a SQLite error after the next audit insert and before commit. Both trees roll back the audit and preserve the previously completed backup. Stock leaves one unreceipted backup and the candidate leaves zero. On retry, the returned SHA-256 matches the new file and audit row. A real offline restore preserves the original fixture state and key identity. A forced filename collision replaces the earlier bytes and adds another audit entry on stock. The candidate refuses it and preserves both the bytes and audit head. A separate injected unlink failure verifies the candidate's exception chain.

On macOS ARM64 with Python 3.11.14, pytest 9.2.0 and cryptography 46.0.4, the same five focused tests gave 3 failures and 2 passes on stock, then 5 passes on the candidate. All 7 adjacent restore-tool tests passed on both. The database and encrypted files were real disposable fixtures. The audit error, name collision and unlink error were injected. This evidence covers same-store operation. Concurrent external writers, process crashes, actual disk exhaustion, native RPC and funded swaps were outside the check.

From contrib/swapnet, run the same regression and controls on each tree.

```sh
PYTHONPATH=. python3 -B -m pytest -p no:cacheprovider -q -s --tb=short \
  tests/test_runtime_recovery_v2.py \
  -k 'test_export_ or encrypted_recovery_roundtrip or recovery_wrong_password_network_and_nonempty_refused'
PYTHONPATH=. python3 -B -m pytest -p no:cacheprovider -q -s --tb=short \
  tests/test_restore_tool.py
```

[Stock log](before.log) · [Candidate log](after.log)
