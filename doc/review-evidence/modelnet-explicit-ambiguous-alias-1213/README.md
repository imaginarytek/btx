# ModelNet ambiguous alias removal

The actual CLI ran on macOS ARM64 with CPython 3.12.12 on base `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. The maintained argv fixture simulated helper replies and alias rows in process.

On stock, reversing two local models with the same alias changed which one lost it. Both cases reported success. The candidate refused before a write, preserved both rows in either order, and passed all 11 tests. Unique and explicit-model removal passed, including repeated rows for one model.

Run `python3.12 -B test/util/modelnet_cli_argv_test.py -v` using the candidate test in both trees. Native signing, catalogue replication and real model weights are untested.

[Stock verdict](before.log) · [Candidate verdict](after.log)
