# ModelNet desktop-handler path checks

Base `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. Candidate `2ebb7ef6401d5ac372ada27b0a8bd53ffc967705`.

On Ubuntu 24.04 x86-64 with GIO 2.80.0, stock launched 3/6 cases. Apostrophe, backslash and literal-percent paths failed at the native launcher. The candidate launched 6/6, and the preview recorder received exactly one BTX URI in every case. The default, plain explicit and spaced paths passed on both. The macOS ARM64 producer checks also went from 3/6 to 6/6.

## Reproduction

Copy the proposed test file to the base and candidate trees, then run `python3 -B contrib/modelnet/test_os_handler_exec.py -v`. Prepend `BTX_TEST_GIO=1` with native GIO to verify that the emitted commands launch the temporary recorder.

[Native Ubuntu job](https://github.com/sunnyriverr/btx/actions/runs/49045469233/job/150861688424)

- [Stock macOS tests](stock.log)
- [Candidate macOS tests](candidate.log)
- [Native before/after verdicts](linux-native-verdict.log)

## Limits

The Ubuntu job used disposable XDG directories and a synthetic preview executable, with the association tool stubbed. Real desktop association, system installation, packaged Atlas and model retrieval were outside scope. Paths combining a percent and an equals sign were outside the tested executable-path contract.
