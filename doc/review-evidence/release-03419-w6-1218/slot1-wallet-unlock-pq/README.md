# Wave 6 Slot 1 — Roll back unlocked PQ seeds on partial `CWallet::Unlock` failure
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-wallet-unlock-pq-rollback` (`cacc17ec`)
- `before.log`: Base `CWallet::Unlock` returned `false` without locking earlier `DescriptorScriptPubKeyMan` instances whose PQ seeds were already decrypted.
- `after.log`: `g++ -fsyntax-only src/wallet/wallet.cpp` with exact `compile_commands.json` flags (0 errors; only pre-existing warning at line 1004 in `RestoreWallet`).
- `controls.log`: Minimal diff against `e59c722714`.
