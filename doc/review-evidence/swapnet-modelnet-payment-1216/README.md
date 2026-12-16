# SwapNet to ModelNet on shipped BTX v0.34.18

On macOS 26.7.3 arm64, the shipped [v0.34.18 archive](https://github.com/btxchain/btx/releases/tag/v0.34.18) at `6a971bc6190155bb3204bcf7fdac9389916c31a4` passed the same-wallet payment and maturity refund on isolated regtest with Bitcoin Core 30.4. The archive SHA-256 was `bb252e23f6036134d260c2a3df68c97294245803fb572213770de20354d8ecaa`. [Executable hashes](binaries.sha256)

- The buyer started with zero BTX. The confirmed BTC→BTX payout was its only spendable BTX input, 39,981,000 atoms. The first ModelNet release payment spent that exact output and paid the claimant 1,900,000 atoms.
- A distinct ModelNet release payment used that transaction's change. The payer restarted before confirmation and recovered the original funding descriptor. The early refund was refused. The original outpoint matured at height 182, and one refund paid 1,900,000 atoms at height 183. A second restart confirmed the one spend and the original SwapNet trade still complete.

[Transaction and restart receipt](receipt.json) · [Selected run milestones](milestones.log)

The test reused Session 2's funded SwapNet fixture and the release's [ModelNet refund recovery](https://github.com/btxchain/btx/blob/6a971bc6190155bb3204bcf7fdac9389916c31a4/test/functional/feature_modelnet_funding_refund_recovery.py) and [funded objective](https://github.com/btxchain/btx/blob/6a971bc6190155bb3204bcf7fdac9389916c31a4/test/functional/feature_swarm_funded_objective.py) assertions. The fixture used diagnostic regtest mining flags and its existing Bitcoin block-submit fallback once. Two local adapter corrections resumed the same wallet and chain. The final verifier only read the already-confirmed transactions. Paid model delivery and production use were outside the test.
