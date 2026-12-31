# release-0.34.20 four-fix evidence

Live target: `release-0.34.20` `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`.

This branch records the four public implementation reports and the four audit notes. It does not change product source. No upstream pull request was opened. No GitHub comment was posted. No private security files are on this branch.

Native ETH and BNB swaps still cannot start. The pinned HTLC has no public-chain runtime. The SwapNet change fails closed with `CONTRACT_UNDEPLOYED`. It does not deploy a contract and does not appoint a deployer.

## Source branches

- `cursor/signer-unclean-restart-292e` `0b774f87ed60eabd8a0b36d45c789b6d8ead9240`. Audit: `attestation-audit.md` PASS. Report: `signer-unclean-restart-292e.md`. Logs: `signer-unclean-restart-292e/`.
- `cursor/model-funding-notice-6723` `b23e68575230a94942451bda2950399caa3ddd29`. Audit: `funding-audit.md` PASS. Report: `model-funding-notice-6723.md`.
- `cursor/nat-modelnet-relay-8683` `e1c8a449e765ff5d225aecd4a5e6df812e795d5a`. Audit: `nat-audit.md` PASS. Report: `nat-relay-host-e03d4799.md`.
- `cursor/swapnet-undeployed-htlc-3feb` `aeb9694c72194875ed653f4c82fc225fd11cefcf`. Audit: `swapnet-audit.md` PASS. Report: `swapnet-undeployed-htlc-e03d4799.md`.

Each source commit has parent `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`.

`cursor/model-funding-notice-6723` and `cursor/nat-modelnet-relay-8683` both edit `src/modelnet/helper.cpp`. A dry merge of those two heads onto `e03d4799` succeeded.

## Bundle SHA-256

- signer-unclean-restart-292e.bundle `fc163b71072f39d1c3d2d3ed87dc4c97638309ce736669b3fdfacc9e79ac900e`
- model-funding-notice-6723.bundle `59e2d4384351e340eac237c6b03e78eb0dcb1b54bc480797ea34b51c3c27af1b`
- nat-modelnet-relay-8683.bundle `4d2048b401ac08459d31fda84fdcd97670814c72402f960cfa883921627d8a30`
- swapnet-undeployed-htlc-3feb.bundle `17aff913e236bbf2d0f3fd20185908a45dad82e4da23e31eec93e0b95b787d7e`
