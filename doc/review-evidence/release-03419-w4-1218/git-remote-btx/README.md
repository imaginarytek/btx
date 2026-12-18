# Evidence: modelnet git-remote-btx unconditional namespace enforcement and force push

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `16cd02f2767ea17c7bc061aebaa91967c18ea072`
- Environment: Linux x86_64, Python 3.12, Git
- `before.log`: `test_git_remote_btx_clone` on stock `git-remote-btx` fails 3 assertions: `git push --force` fails with `BTX035_STATE`, and pushing `refs/internal/evil` succeeds both without `connect` and after `connect git-upload-pack`
- `after.log`: `test_git_remote_btx_clone` passes 8/8
- `controls.log`: all 5 ModelNet `test_git_remote_btx*.py` suites pass
