# Wave 5 Slot 7 — SwapNet pull EVM claim credit independently of own BTX leg state
- Target base: `btxchain/btx@release-0.34.19` (`0282a0be358a42fe62db189409fcfad50d283e01`)
- Branch: `fix/r03419-evm-claim-withdraw-independent` (`d84f63cd`)
- `before.log`: Base `coordinator.py` `tick_one` only withdrew EVM claim credit after the own BTX leg also settled, trapping claimed ETH when BTX leg stalled or expired.
- `after.log`: Targeted `test_evm_claim_withdraw_independent.py` PASS (2/2).
- `controls.log`: Full SwapNet Python unittest suite PASS (192 tests).
