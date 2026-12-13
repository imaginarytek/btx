# ModelNet Git helper unavailable journal

On `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a` the genuine stock Git CLI listed and cloned a scratch repository with its journal temporarily unavailable. Both returned 0 while stderr reported `BTX035_STATE`. The original journal was saved byte for byte.

The matching candidate returned 128 for both commands and still reported the native helper diagnostic. A genuinely fresh listing still succeeded with no refs. The healthy listing gave the exact original main commit, and restoring the saved journal recovered it. All four existing push refusal fixtures passed. The existing real-Git push, clone and fast-forward pull passed on both trees.

macOS ARM64, Apple Git 2.50.1 and CPython 3.12.12; all state was disposable and local. Run `python3.12 -B contrib/modelnet/test_git_remote_btx_state_errors.py` on both trees using the candidate test file. Network transport, Windows and other corrupt-state classes were outside the test.

[Stock verdict](before.log) · [Candidate verdict](after.log) · [Healthy Git controls](controls.log)
