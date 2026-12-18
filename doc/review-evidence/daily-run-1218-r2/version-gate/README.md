# Release archive version gate accuracy (`verify_release_btxd.py`)

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. Ubuntu 24.04 x86-64, Python 3.12.16.

- [Stock with the regression tests](before.log): all 4 cases in `ReleaseVersionGateTest` failed (`v0.34.18-rc1` and `v0.34.18.1` passed inside `btx-0.34.18/`, stale macOS `btx-qt.app/Contents/MacOS/btx-qt` passed, 4-part `btx-0.33.4.2/` and hyphenated `btx-0.35.0-rc1/` skipped the gate, and `btx-atlas.real` with third-party `tauri-cli-v2.12.4` / URL strings falsely failed).
- [Focused candidate](after.log): all 4 cases in `ReleaseVersionGateTest` passed (`0.062s`).
- [Neighboring controls](controls.log): all 63 tests in `test/util/verify_release_btxd_test.py` and all 61 tests in `test/util/package_release_archive_test.py` passed (124/124).

Reproduce from repo root:
`python3 test/util/verify_release_btxd_test.py -v`

Live downloaded macOS/Windows release archives remain untested.
