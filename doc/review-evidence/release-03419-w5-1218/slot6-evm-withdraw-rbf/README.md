# Wave 5 Slot 6 — SwapNet EVM `withdraw()` replacement / RBF fee bumping
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-evm-withdraw-rbf` (`7a7fa27a`)
- `before.log`: Base `fee_bump.py` / `evm_driver.py` lacked replacement support for stuck `withdraw()` transactions.
- `after.log`: Targeted `test_evm_withdraw_rbf.py` PASS (3/3).
- `controls.log`: Full SwapNet Python unittest suite PASS (193 tests).
