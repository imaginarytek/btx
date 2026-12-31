---
cursor:
  subagentId: "bc-e3938a9a-84e9-527e-99cf-57b11e02a2de"
---

# Funded release settlement audit

**Verdict: PASS**

Bundle `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/audit-four-fixes-e116/model-funding-notice-6723.bundle` matches the expected head, parent, branch, and the file list in `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/model-funding-notice-6723.md`. `exportmodelfundingnotice` and `importmodelfundingnotice` are registered. The notice carries the refund public key and a refund-key signature. The refund private key stays in the funder wallet. `automatic_spend_atoms` stays 0. Nothing was pushed, no pull request was opened, and no spend path was exercised.

## Identity

| Check | Result |
|---|---|
| Fetched parent | `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` (`release: find Metal libraries inside the versioned archive directory`) |
| Bundle verify | okay; requires that parent |
| Unbundled head | `b23e68575230a94942451bda2950399caa3ddd29` |
| Head parent | `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` (match) |
| Bundle ref | `refs/heads/cursor/model-funding-notice-6723` |
| Commits on parent | one: `modelnet: let a publisher settle a funded campaign from a signed notice` |
| Report file list vs `git diff --name-only` | exact match, 13 files, +948 / −8 |
| Parent tree notice RPCs | absent |

Report files, all present in the diff:

- `doc/modelnet/economics.md`
- `src/modelnet/helper.cpp`
- `src/rpc/client.cpp`
- `src/rpc/modelnet.cpp`
- `src/test/fuzz/rpc.cpp`
- `src/test/modelnet_funding_tests.cpp`
- `src/wallet/model_funding.cpp`
- `src/wallet/model_funding.h`
- `src/wallet/wallet.h`
- `src/wallet/walletdb.cpp`
- `src/wallet/walletdb.h`
- `test/functional/feature_modelnet_funding_notice.py`
- `test/functional/test_runner.py`

## Required checks

### RPCs exist

`RegisterModelNetRPCCommands` registers `exportmodelfundingnotice` and `importmodelfundingnotice`. `src/rpc/client.cpp` converts `importmodelfundingnotice` argument 0 as an object named `notice`. Both names are on the RPC fuzzer denylist. The functional test asserts `exportmodelfundingnotice` is in `help`.

### Refund private key is not given to the publisher

`ModelFundingNotice` holds public terms only: `release_id`, `funding_txid`, `vout`, `amount_atoms`, `key_hash`, `claimant`, `refund_pubkey`, `refund_height`, `network_genesis`, `signature`.

`ModelFundingNoticeToJson` writes those fields plus `schema` and `automatic_spend_atoms`. There is no `refund_privkey` or other secret field.

`SignModelFundingNotice` looks up the refund public key in the local wallet, signs the notice digest with that wallet-held PQ key, and writes only the signature hex. Export reads journaled `model_refund_pubkey` from the funder wallet transaction. Import verifies the signature with `CPQPubKey` and stores the same public JSON in the publisher wallet (`modelfundnotice`). The publisher can rebuild the HTLC descriptor from the refund public key. A refund still needs the funder's private key; the functional test rebuilds and broadcasts the refund from the funder wallet after `refund_height`.

### `automatic_spend_atoms` stays 0

- Notice JSON always writes `"automatic_spend_atoms": "0"`.
- Export adds `"automatic_spend": 0`.
- Import adds `"automatic_spend": 0` and `"automatic_spend_atoms": "0"`, and tells the caller to claim with `buildhtlcclaim` and never `auto_pay`.
- `getmodelfundingsettlement` still returns `"automatic_spend_atoms": "0"`.
- Helper `getmodelrelease` still returns `"automatic_spend_atoms": 0`.
- Export and import sign, verify, and store. They do not call prepare, sign, submit, or broadcast.
- `ParseFrozenFundingQuote` still refuses nonzero `auto_pay` / `automatic_spend` / `automatic_spend_atoms`.

## Settlement path vs the report

The report claim holds in source:

1. Before import, `getmodelfundingsettlement` with omitted refund terms looks up a wallet-local notice by `funding_txid`. If none is stored, it throws `refund_pubkey and refund_height are required unless a funding notice is imported`.
2. The funder exports a notice signed by the refund key. The publisher imports it only for a campaign with `created_locally` true, after genesis, signature, campaign `refund_height` / `key_hash`, output script, amount, and unspent-outpoint checks.
3. After import, settlement can fill the quote from the stored notice. Economics observation joins notice outpoints from the local wallet. The publisher rebuilds the claim descriptor.
4. Notices stay in `CWallet::m_model_funding_notices`. Search and feed are not given the notice schema. Peer/restricted views still drop `output_script` and `funding_outpoints`.

## Scope of this audit

This pass is a bundle, parent, diff, and source audit. The report's RelWithDebInfo unit and functional runs were not repeated here. No compile, push, pull request, or spend was done.

## Residual notes (not a fail)

- `FindModelFundingNoticeByTxid` and wallet load parse stored JSON and do not re-verify the signature. Import verifies before store.
- Restricted `getmodelrelease` still drops only `output_script` and `funding_outpoints`. The new `created_locally` boolean can appear on that view. It is not a key and not a notice.
- Import accepts an unconfirmed unspent funding output. Settlement observation is a separate call.
