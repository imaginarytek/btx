---
cursor:
  subagentId: "bc-5de14e20-369a-5abe-b587-697ab7b4292e"
---

# Signer unclean-restart missing-index vote

Local fix only. No push, no pull request, no live-network action.

## Target

- Live work SHA: `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` (`release-0.34.20`)
- Branch: `cursor/signer-unclean-restart-292e`
- Worktree: `/tmp/btx-signer-restart-292e`
- Commit: `0b774f87ed60eabd8a0b36d45c789b6d8ead9240`
- Shared checkout `/agent/repos/btx` stayed on fork `main`

## Problem

After an unclean attestation-signer stop, a durable local vote can name a hash the lazily flushed block index never stored. Restart loads that vote before the index. Nothing disconnects the missing hash, so `SignAuthoritative` refuses the replacement block at that height (`HasLocalSignatureAtHeight`, then competing quorum). Named on #464 as closed #351. Ranking: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/daily-run-hardest-report-separate.md`.

## Fix

After chainstate load, and not during `-reindex`, release this signer's local votes whose hashes are absent from the block index. The release marks the hash off the active chain, drops the local-signature hint, withdraws the live local vote, and records the durable withdrawal. A competing quorum whose hash is still in the index stays occupied.

## Files

- `/tmp/btx-signer-restart-292e/src/init.cpp`
- `/tmp/btx-signer-restart-292e/src/node/matmul_trusted_attestations.cpp`
- `/tmp/btx-signer-restart-292e/src/node/matmul_trusted_attestations.h`
- `/tmp/btx-signer-restart-292e/src/matmul/trusted_exact_replay_attestation.cpp`
- `/tmp/btx-signer-restart-292e/src/matmul/trusted_exact_replay_attestation.h`
- `/tmp/btx-signer-restart-292e/src/test/matmul_trusted_mirror_tests.cpp`

## Build

RelWithDebInfo only (`CMAKE_BUILD_TYPE=RelWithDebInfo`). Never Release. This Ubuntu host has OpenSSL 3.0, so both trees were configured with `-DWITH_MODELNET=OFF` and `-DENABLE_WALLET=OFF`. CPU matmul: `BTX_MATMUL_BACKEND=cpu`.

Fixed `btxd` from commit `0b774f87`:

- Binary: `/tmp/btx-signer-restart-292e/build/bin/btxd`
- Version: `BTX daemon version v0.34.20`
- `file`: ELF with `debug_info`, not stripped
- SHA-256: `e86bb2b858d42844f3584b0887500daf177bbb5685776f610304afe6cdbe2ba6`
- mtime: 2026-12-31 21:13 AEST
- Also built: `btx-cli`, `test_btx`

Unfixed `btxd` from live SHA `e03d47993` for the before run:

- Binary: `/tmp/btx-signer-restart-unfixed-e03d4799/build/bin/btxd`
- SHA-256: `844aff0cbfcea40accf3947bac673c7ae14dd0cf11090cb64e0197f79c82eca0`
- mtime: 2026-12-31 21:26 AEST

## Unit tests

Previously run on `test_btx`:

- `matmul_trusted_mirror_tests/restart_missing_index_vote_does_not_occupy_replacement` — pass
- `matmul_trusted_mirror_tests/restart_indexed_competing_quorum_still_occupies` — pass
- `matmul_trusted_mirror_tests` (full suite) — pass
- `trusted_exact_replay_attestation_tests` — pass

## Functional kill/restart

Local two-node regtest. Signer is node0 with M=1. Prefix through height 8 is flushed with `gettxoutsetinfo`. The signer then attests X at height 9 and is SIGKILL'd before the index flush. The miner invalidates X and mines replacement Y plus one more block. The signer restarts, X is absent from the index, the nodes sync, and Y is checked.

Unclean stop evidence: after X is attested, the signer `debug.log` jumps from RPC to a fresh `BTX version` init with no `Shutdown:` in between. Restart loads the flushed prefix only (`heights=0...8`). Shielded state reports that X is not in the block index.

### Before (unfixed `e03d47993`)

Run 2026-12-31 21:26 AEST. Log: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/signer-unclean-restart-292e/before.log` and `/tmp/btx-signer-restart-292e/logs/before.log`.

- Flushed prefix height 8. X `2754abc3bc1cdee91e01407f27bca9113aea3f05ea609176481e03b365baeb50` at height 9.
- After kill and restart, signer height 8, X unknown.
- Durable store still held 4 attestation records, including the missing X vote.
- Replacement Y `6aca83dc8a5ab56d484e7164bc278347566a91cc84fa036a44c459fbd28dbf41` connected, then `Failed to create MatMul ExactReplay attestation ... result=height-occupied`.
- After 60s, Y was still unattested. RPC: `Attestation signing failed: height-occupied (-32603)`.
- The stall reproduced.

### After (fixed `0b774f87`)

Run 2026-12-31 21:15 AEST. Log: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/signer-unclean-restart-292e/after.log` and `/tmp/btx-signer-restart-292e/logs/after.log`.

- Flushed prefix height 8. X `ea75055277290b0c9538162b1f00d39160dc1d92f85aac41fb163bd65ea50bf4` at height 9, attested (`getmmattest ... reason=cached`).
- After kill and restart, signer height 8, X unknown.
- Signer log: `released local mint slot at height 9 after active-chain disconnect of ea750552...` and `released 1 local vote(s) for blocks missing from the block index after restart`.
- Replacement Y `9492d00abe05ff3a968a806b293ed16ea1ba6d3e3db3f19249c39072a7ac1d1f` attested. Framework: `Y attested after restart? True`.
- The signer attested the replacement.

### Controls (fixed `0b774f87`)

Run 2026-12-31 21:15 AEST. Log: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/signer-unclean-restart-292e/controls.log` and `/tmp/btx-signer-restart-292e/logs/controls.log`.

- Indexed competing twin: X `05ab748cd60ce7ffee5052674e2d7ff0b6ad1a8c0e2dd1e4a9ccb258aa9f4912` stayed the tip and stayed attested. Twin Y `1bffa1803267b82d86a78f12aee5c7cfaaaa7875900303d77283c186cde6ea4b` was accepted as a height-9 header (`submitblock` returned `inconclusive` with `-randomtiebreak=0`) and stayed unattested. The indexed competing quorum still occupied the height.
- Clean stop, replace X, restart: replacement Y2 `c3f9800af830618117fc2e74fb680df05b6f404b578da59bb8b847a6fd911aad` attested.
- `-reindex` restart did not log a missing-index release. Framework: `reindex control passed`.

## Outcome

- Commit: `0b774f87ed60eabd8a0b36d45c789b6d8ead9240`
- `btxd` built: yes, RelWithDebInfo
- Restart: unfixed signer left the replacement unattested (`height-occupied`); fixed signer attested the replacement after the same kill/replace path; an indexed competing twin still occupied the height
- No leftover `btxd` processes. No push, no PR, no live network.
