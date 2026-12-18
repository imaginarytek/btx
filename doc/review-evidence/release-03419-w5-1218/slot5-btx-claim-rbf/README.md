# Wave 5 Slot 5 — BTX HTLC claim RBF presign template support (`createhtlcclaim` + SwapNet)
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-btx-htlc-claim-rbf` (`7b6ca93f`)
- `before.log`: Base `drivers.py` `prepare_claim_template` failed on RBF fee bumps when funding UTXO was already spent by an unconfirmed claim.
- `after.log`: Targeted `test_btx_claim_rbf_presign.py` PASS (2/2) + `py_compile wallet_htlc_presign.py` OK + `g++ -fsyntax-only` 0 errors on `coin.cpp`, `interfaces.cpp`, `spend.cpp`.
- `controls.log`: Full SwapNet Python unittest suite PASS (192 tests).
