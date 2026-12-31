---
cursor:
  subagentId: "bc-1bba479b-9443-5002-a826-407616f4880a"
---

# Attestation unclean-stop audit

**Result: pass**

Checked 2026-12-31 22:15 Australia/Brisbane. Audit only. No compile, no push, no pull request, no live BTX network.

## Reason

The bundle head is `0b774f87ed60eabd8a0b36d45c789b6d8ead9240`, its parent is `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`, and the six-file diff matches `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/signer-unclean-restart-292e.md`. The before, after, and controls logs show the claimed restart result: unfixed `e03d4799` left replacement Y unattested with `height-occupied`; fixed `0b774f87` released the missing-index vote and attested Y; an indexed competing twin stayed unattested; a clean-stop replacement attested; `-reindex` skipped the missing-index release.

## Bundle and parent

- Fetched `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` into the local object store. Shared checkout `/agent/repos/btx` stayed on `main` `476f3f23e15228bb3e6119ed1e139a9b25424ce8`.
- Bundle: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/audit-four-fixes-e116/signer-unclean-restart-292e.bundle`
- Bundle SHA-256: `fc163b71072f39d1c3d2d3ed87dc4c97638309ce736669b3fdfacc9e79ac900e`
- `git bundle verify`: okay. Requires `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`. Head `refs/heads/cursor/signer-unclean-restart-292e` = `0b774f87ed60eabd8a0b36d45c789b6d8ead9240`.
- Unbundled under `/tmp/audit-signer-unclean-292e`. One commit on the parent. Subject: `matmul: release a signer's votes for blocks missing from the index after restart`.
- Parent tree has neither `ReleaseLocalVotesOutsideBlockIndex` nor `WithdrawLocalVote`.

## Diff vs report

Report files match the name-status list. Stat: 6 files, 253 insertions, 0 deletions.

- `/tmp/audit-signer-unclean-292e/src/init.cpp` — after chainstate load, if this process has a local signer and `do_reindex` is false, release local votes whose hashes `LookupBlockIndex` does not find.
- `/tmp/audit-signer-unclean-292e/src/node/matmul_trusted_attestations.cpp` and `.h` — `ReleaseLocalVotesOutsideBlockIndex` copies local signed hashes, adds local PQ quorum votes, then for each missing hash runs the disconnect occupancy release, `WithdrawLocalVote`, hint drop, and durable withdrawal.
- `/tmp/audit-signer-unclean-292e/src/matmul/trusted_exact_replay_attestation.cpp` and `.h` — `WithdrawLocalVote` drops only this process's secp and PQ votes.
- `/tmp/audit-signer-unclean-292e/src/test/matmul_trusted_mirror_tests.cpp` — `restart_missing_index_vote_does_not_occupy_replacement` and `restart_indexed_competing_quorum_still_occupies`.

That matches the report: after chainstate load, and not during `-reindex`, release this signer's local votes whose hashes are absent from the block index; an indexed competing quorum stays occupied. `-reindex` rebuilds the index later in `ImportBlocks`, so the skip is in the right place.

## Logs vs claimed restart result

Logs:

- `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/signer-unclean-restart-292e/before.log`
- `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/signer-unclean-restart-292e/after.log`
- `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/signer-unclean-restart-292e/controls.log`

Hashes, commits, and binary SHA-256 values named in the report appear in those logs. Leftover `/tmp/btx-signer-restart-*` trees and binaries were already gone, so this audit did not re-hash `btxd` or re-run the kill/restart. No `btxd` process was running.

### Before (`e03d4799`, 2026-12-31 21:26 Australia/Brisbane)

- Flushed prefix height 8. X `2754abc3bc1cdee91e01407f27bca9113aea3f05ea609176481e03b365baeb50` at height 9.
- After restart, signer height 8, X unknown. Index `heights=0...8`. Shielded state: X is not in the block index. Durable load verified 4 records.
- Y `6aca83dc8a5ab56d484e7164bc278347566a91cc84fa036a44c459fbd28dbf41` connected, then `Failed to create MatMul ExactReplay attestation ... result=height-occupied`.
- After 60s, `Y attested after restart? False last_error=Attestation signing failed: height-occupied (-32603)`.

### After (`0b774f87`, 2026-12-31 21:15 Australia/Brisbane)

- Flushed prefix height 8. X `ea75055277290b0c9538162b1f00d39160dc1d92f85aac41fb163bd65ea50bf4` attested (`getmmattest ... reason=cached`).
- After restart, signer height 8, X unknown. Index `heights=0...8`. Durable load verified 4 records.
- Signer log: `released local mint slot at height 9 after active-chain disconnect of ea750552...` and `released 1 local vote(s) for blocks missing from the block index after restart`.
- Y `9492d00abe05ff3a968a806b293ed16ea1ba6d3e3db3f19249c39072a7ac1d1f` connected. `Y attested after restart? True`.

### Controls (`0b774f87`, 2026-12-31 21:15 Australia/Brisbane)

- Twin Y `1bffa1803267b82d86a78f12aee5c7cfaaaa7875900303d77283c186cde6ea4b` submitted while X `05ab748cd60ce7ffee5052674e2d7ff0b6ad1a8c0e2dd1e4a9ccb258aa9f4912` stayed the tip. `submitblock` returned `inconclusive`. `twin Y attested while X occupies? False`.
- Clean stop, replace X, restart: Y2 `c3f9800af830618117fc2e74fb680df05b6f404b578da59bb8b847a6fd911aad` attested.
- `-reindex` restart logged `Command-line arg: reindex=""` and `Reindexing finished`. Framework: `reindex control passed`. The stored excerpt does not contain a missing-index release line.

## Limits

The stored logs are excerpts. The report's unclean-stop sentence about a `debug.log` jump with no `Shutdown:` is not in those excerpts; the restart index (`heights=0...8`, X unknown) is. Unit tests named in the report were not re-run here.
