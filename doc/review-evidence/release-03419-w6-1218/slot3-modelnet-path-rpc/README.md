# Wave 6 Slot 3 — Include share-file path RPCs in `modelnet::IsServerPathMethod`
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-modelnet-server-path-rpc-restriction` (`98d85e22`)
- `before.log`: Base `IsServerPathMethod` omitted `decoderesource`, `decoderesourceuri`, `openbtxuri`, `openmodelshare`, and `getmodel`.
- `after.log`: `g++ -fsyntax-only src/rpc/modelnet.cpp` with rewritten worktree `-I` flags (0 errors, 0 warnings).
- `controls.log`: `py_compile test/functional/rpc_modelnet_wallet_restriction.py` OK + `helper.h` disjointness check confirming all 5 methods are in `IsServerPathMethod` and absent from `IsWalletObservationRead`.
