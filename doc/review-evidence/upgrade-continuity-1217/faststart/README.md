# FastStart refuses non-executable replacement launchers

Exact main source `92c2a3dee5506cc10908a860c32967eec6884a00`, same tree as the shipped v0.34.18 source. macOS ARM64, Python 3.11.14, real disposable tar and ZIP files.

- [Stock](before.log) passed the existing installer tests and the Windows permission control. The two new subcases reproduced a successful replacement whose daemon or CLI lacked execute permission.
- [Candidate](after.log) refused both bad tarballs while the original daemon and CLI fixtures still executed. All 43 tests passed. Valid replacement, Windows ZIP installation and existing Mac signing controls passed.

Run `python3 -B test/util/btx_agent_setup_test.py -v` with the same tests on both trees. The launcher executables are local shell fixtures, the Windows files are inert ZIP fixtures, and signing responses are simulated. The shipped archives were not rebuilt or replaced, and no live daemon or wallets were exercised.
