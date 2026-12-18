# Release bundle signer 3-tuple unpack fix (`sign_release_bundle.py`)

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. Ubuntu 24.04 x86-64, Python 3.12.16.

- [Stock test run](before.log): 2/2 existing tests in `test/util/sign_release_bundle_test.py` errored with `ValueError: too many values to unpack (expected 2)` at `scripts/release/sign_release_bundle.py:32`.
- [Focused candidate](after.log): all 3 tests in `test/util/sign_release_bundle_test.py` passed (`0.040s`), including fingerprint pinning, signer-mismatch rollback, and already-signed refusal.
- [Neighboring controls](controls.log): all 34 tests in `test/util/publish_github_release_test.py` passed (`0.209s`).

Reproduce from repo root:
`python3 test/util/sign_release_bundle_test.py -v`

Real OpenPGP hardware/key signing remains untested.
