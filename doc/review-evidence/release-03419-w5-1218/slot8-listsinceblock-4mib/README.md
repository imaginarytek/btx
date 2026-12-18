# Wave 5 Slot 8 — SwapNet `listsinceblock` fallback for >4 MiB blocks
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-swapnet-listsinceblock-large-block` (`11b3ec1a`)
- `before.log`: Base `drivers.py` `_wallet_spend` / `embedded.py` failed to locate HTLC spends inside blocks exceeding the 4 MiB RPC block-read cap.
- `after.log`: Targeted `test_spending_*.py` + `test_watch_spend_lookup.py` PASS (12/12) + `g++ -fsyntax-only src/swapnet/node.cpp` OK.
- `controls.log`: Full SwapNet Python unittest suite PASS (191 tests).
