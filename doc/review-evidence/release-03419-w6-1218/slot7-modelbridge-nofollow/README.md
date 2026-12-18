# Wave 6 Slot 7 — `modelbridge.py` `O_NOFOLLOW` + `fstat` open
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-modelbridge-nofollow-open` (`7ed950e2`)
- `before.log`: Base `open_span` opened paths with `path.open("rb")`, allowing symlink TOCTOU after `lstat()`.
- `after.log`: `python3 contrib/modelbridge/test_modelbridge.py` 4/4 OK (including symlink refusal regression test).
- `controls.log`: Diff stat + `py_compile modelbridge.py` OK.
