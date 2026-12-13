# ModelNet saved-card inspection on the integrated branch

Integrated release head `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a` includes the #1352 retrieval fixture changes. PR #1371 completes the separate read-only inspection workflow. The branch update preserves both sets of tests in the same fixture.

On macOS ARM64 and CPython 3.12.12, the real CLI used a scratch Unix socket and simulated helper replies. Stock failed the same six card subcases in the combined 12-test suite. The candidate passed all 12 tests. Relative and absolute card results matched the direct URI; replies and refuses used one read RPC, and the merged retrieval controls passed. Native helper, download and actual model checkout were outside the check.

Run `TMPDIR=/tmp python3.12 -B test/util/modelnet_cli_get_test.py -v` using the combined test file in both versions.

[Stock](before.log) · [Candidate](after.log)
