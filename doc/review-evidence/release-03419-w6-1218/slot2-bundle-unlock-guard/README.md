# Wave 6 Slot 2 — Relock wallet if `WalletBundleUnlockSession` setup throws after unlock
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-wallet-bundle-unlock-exception` (`3127cfa8`)
- `before.log`: Base `WalletBundleUnlockSession` ctor left wallet unlocked if `TopUpKeyPool()` or `MaybeRehydrateSpendingKeys()` threw before `m_unlocked_by_rpc = true`.
- `after.log`: `g++ -fsyntax-only src/wallet/rpc/backup.cpp` with exact `compile_commands.json` flags (0 errors, 0 warnings).
- `controls.log`: Minimal diff against `e59c722714`.
