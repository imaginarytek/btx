# Wave 6 Slot 5 — `git-lfs-btx` digest checks, `O_NOFOLLOW` downloads, and exclusive temp files
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-git-lfs-btx-integrity-symlink` (`d503457c`)
- `before.log`: Base `handle_upload` used predictable `.{oid}.tmp` and `handle_download` followed symlinks without verifying `sha256(raw) == oid` or optional `sha384`.
- `after.log`: `python3 contrib/modelnet/test_git_lfs_btx.py` PASS (includes corrupt object, symlink download, bad optional `sha384`, and pre-existing tmp symlink tests).
- `controls.log`: Diff stat + `py_compile git-lfs-btx` OK.
