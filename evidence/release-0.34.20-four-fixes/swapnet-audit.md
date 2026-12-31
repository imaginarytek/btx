---
cursor:
  subagentId: "bc-cfce388c-3a94-53cd-a465-6cee2f39b903"
---

# SwapNet undeployed HTLC audit

**Result: PASS**

Empty runtime at the configured HTLC address fails closed with `CONTRACT_UNDEPLOYED`. The pinned CREATE2 address is unchanged. The diff does not invent another contract address and does not claim that native ETH or BNB swaps can start.

## Scope

Audit only. No push, no pull request, no contract deployment, no spend, and no broadcast. The shared checkout `/agent/repos/btx` stayed on `main` at `476f3f23e15228bb3e6119ed1e139a9b25424ce8`.

- Bundle: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/audit-four-fixes-e116/swapnet-undeployed-htlc-3feb.bundle`
- Bundle SHA-256: `17aff913e236bbf2d0f3fd20185908a45dad82e4da23e31eec93e0b95b787d7e`
- Implementation report consulted: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/swapnet-undeployed-htlc-e03d4799.md`
- Expected head: `aeb9694c72194875ed653f4c82fc225fd11cefcf`
- Expected parent: `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`
- Branch: `cursor/swapnet-undeployed-htlc-3feb`

## Identity

`e03d47993a3b3e38a37db5a40d70c6adff0cb41a` was missing locally and was fetched from `origin` first. That fetch also brought the bundle prerequisite `cbaa5007c8dfb650cf96835262cd68c6c7f23df5`, which is the parent of `e03d4799`. `git bundle verify` then succeeded, and the bundle was unbundled.

| Check | Observed |
|---|---|
| Bundle ref | `aeb9694c72194875ed653f4c82fc225fd11cefcf refs/heads/cursor/swapnet-undeployed-htlc-3feb` |
| Bundle prerequisite | `cbaa5007c8dfb650cf96835262cd68c6c7f23df5` |
| Unbundled head | `aeb9694c72194875ed653f4c82fc225fd11cefcf` |
| Head parent | `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` |
| Commits on top of parent | 1 |
| Subject | `swapnet: fail closed when the pinned HTLC has no chain code` |
| Diffstat | 5 files, 87 insertions, 6 deletions |

Parent of `aeb9694c` is `e03d4799`. Confirmed.

## Fail closed with `CONTRACT_UNDEPLOYED`

Parent `contrib/swapnet/swapnet/evm.py` treated empty code as `CONTRACT_CODE` (`require(raw and keccak256(raw).hex()==self.runtime_hash, 'CONTRACT_CODE', ...)`).

Head `check_chain` now splits that check:

1. Empty `eth_getCode` raises `CONTRACT_UNDEPLOYED` with an operator message that names the configured contract, says this release does not send the creation transaction and does not appoint a deployer, and says native ETH and BNB swaps cannot start until the pinned creation code is deployed.
2. Non-empty foreign runtime still raises `CONTRACT_CODE`.

`EVMDriver.ready()` calls `adapter.check_chain()`. Quote accept, maker market enable, proposal receive, and `setswapassetpolicy` call `ready()`. `listswapassets` now copies `SwapError.message` onto a not-ready row. `getswapreadiness` returns those same asset rows.

Python tests on the unbundled tree:

```
python3 -m pytest tests/test_evm_undeployed_contract.py tests/test_evm_check_cache.py tests/test_bitcoin_watch_readiness.py tests/test_evm_policy_load.py tests/test_evm_bnb_profile.py -q
```

22 passed. The new tests cover empty code → `CONTRACT_UNDEPLOYED`, foreign runtime → `CONTRACT_CODE`, and `listswapassets` reporting `ready: false`, `reason: CONTRACT_UNDEPLOYED`, and the operator message.

## No invented contract address

`contrib/swapnet/swapnet/deployment.py` is not in the diff. Parent and head both pin:

`CONTRACT='0x944c528f2e206a93ceb32b4723cd25daa8f303ef'`

The runtime check still uses `self.contract` from the configured adapter. The error text interpolates that same address. Docs still name the existing CREATE2 recommendation `0x944C528F2e206a93CEb32B4723cd25DAa8f303EF`. No substitute HTLC address appears in the five changed files.

## Does not claim swaps can start

Changed docs say the opposite:

- `doc/swapnet/OPERATIONS.md`: until someone sends the pinned creation transaction, a configured EVM asset fails closed with `CONTRACT_UNDEPLOYED`. The asset stays unusable. The node does not invent another contract address and does not treat empty code as a usable HTLC.
- `doc/swapnet/RPC.md`: a native ETH or BNB swap cannot start until the pinned creation code is deployed.

The operator error in `evm.py` also says those swaps cannot start.

## Live chain read (read-only)

2026-12-31 22:10 Australia/Brisbane, `eth_getCode` at the pinned HTLC:

- Ethereum `https://cloudflare-eth.com` block `0x1982cdb` and `https://ethereum.publicnode.com` block `0x1982cdc`: HTLC `0x`, proxy 69 bytes
- BNB Smart Chain `https://bsc-dataseed.binance.org` and `https://bsc.publicnode.com` block `0x87f4017`: HTLC `0x`, proxy 69 bytes

That matches the operations-doc claim that public-chain native ETH and BNB swaps still cannot start. No transaction was sent.

## Limits

This audit did not compile `btxd` and did not re-run the original RelWithDebInfo build. The pass is identity, source, Python tests, and read-only chain reads.
