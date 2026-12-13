# Preserve the first helper refusal during free ModelNet retrieval

On `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`, the actual CLI used a scratch Unix socket on macOS ARM64 and CPython 3.12.12. The helper replies were simulated. Stock repeated a busy canonical URI request and used alias discovery plus another retrieval after an IO error. Both happened in pull and resume.

The candidate preserved the first structured error after one FREE_ONLY request. Stock failed all four refusal subcases and the candidate passed all 10 tests. Its legacy alias, relative-card and paid-mode controls passed. The clean local composition with #1371 passed all 13 tests.

Run `TMPDIR=/tmp python3.12 -B test/util/modelnet_cli_get_test.py -v` with the candidate test on both trees. Live saturation, prior-version native helper integration and actual storage faults remain untested.

[Stock verdict](before.log) · [Candidate verdict](after.log) · [Composition with #1371](composed.log)
