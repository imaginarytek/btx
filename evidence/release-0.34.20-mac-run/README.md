# release-0.34.20 Mac-run evidence

Live target: `release-0.34.20` `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`.

This branch records public measurements and the Windows ModelNet-on node audit. It does not change product source. No upstream pull request was opened. No GitHub comment was posted.

## What passed

- Windows ModelNet-on RelWithDebInfo `btxd.exe` source branch `cursor/windows-node-build-503b` at `6a779dee6f1f2568d6e51ca279ca6c025f560641`. Bundle SHA-256 `14d94b2d725ea3acb071f764456d2be5411c43e7d21b1de4587ffe8f3b762469`. Parent chain `09c78507f35fefaa919422eb45a6b90020bf6169` then `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`. Diff is 23 files of MSVC/ModelNet portability. See `windows-node-build.md`.
- Published Linux CPU archive SHA-256 `711c7e123174b65b3d6655034664f17dc082d4846cb7ae27118b3d6d849ef9d9` still requires `GLIBC_2.38`. Remeasured on this audit. See `linux-glibc.md`.

## What is recorded only

- Ubuntu 22.04 local archive SHA-256 `5d6eed99639ca3f0e0eff77034da4d14ae763d5f36610a7b5e211ad34a7fddda` is the worker measurement. That archive was not present on this audit host, so the hash was not recomputed here. No source branch.
- Mainnet catch-up on Ubuntu CPU and on this Mac both stayed at height 228000. No patch. See `mainnet-catchup.md` and `mainnet-catchup-metal.md`.
- macOS notarization was not done. No signing identity. Issue 1449 stays open.

## What still fails

- Windows all-target wrapper still fails on `btx-modelnet-crypto`.
- Windows helper spawn is unsupported.
- Windows pre-push `before.log` / `after.log` / `controls.log` were not assembled. This audit host did not re-run the Windows start.
- Published `v0.34.20` Linux CPU archive still needs `GLIBC_2.38`.
- Catch-up did not leave height 228000 on the measured hosts.
- Notarization remains blocked.
