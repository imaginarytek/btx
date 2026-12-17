# An upgrade staged with restart disabled keeps the serving release

Exact main source `92c2a3dee5506cc10908a860c32967eec6884a00`, same tree as the shipped v0.34.18 source. macOS ARM64, Bash 3.2, Python 3.11.14.

- [Stock regression](before.log) starts A from its managed release tree with `current` pointing to A, prepares B and runs the original updater with automatic restart disabled. The updater entered the stop phase and A's process exited.
- [Stock controls](before-controls.log) confirmed previously staged three-version pending, healthy requested restart and explicit target selection.
- [Candidate](after.log) passed the same new case and all 34 retained cases. The original PID and `current` pointer stayed on A, B was staged, and the installer reported pending restart.

Run `BTX_MIN_FREE_GB=0 python3 -B test/functional/feature_autoupdate_installer.py` from a tree with the matching regression. The stock assertion uses the new test with stock `install.sh`. The disk override is for the disposable no-build fixture. Signature checks, daemon builds and BTX RPC responses were simulated. The fixture's actual processes and filesystem links were used. Native signed release replacement and live wallets were not tested.
