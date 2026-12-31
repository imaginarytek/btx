---
cursor:
  subagentId: "bc-b0355dec-9678-52dc-9ac4-964857d6a330"
---

# NAT ModelNet host path audit

**Result: PASS**

The bundle, parent, head, and report agree. The report claims a loopback reverse-relay search and acquire. The unbundled diff is that relay path.

## Scope

Audit only. No compile, no test re-run, no push, no PR, no live ModelNet or monetary traffic.

- Bundle: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/audit-four-fixes-e116/nat-modelnet-relay-8683.bundle`
- Bundle SHA-256: `4d2048b401ac08459d31fda84fdcd97670814c72402f960cfa883921627d8a30`
- Report: `/cursor/stores/bc-ef6e5ce1-5cb8-4664-96f2-20a521b3308d/internal/nat-relay-host-e03d4799.md`
- Expected head: `e1c8a449e765ff5d225aecd4a5e6df812e795d5a`
- Expected parent: `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`
- Branch: `cursor/nat-modelnet-relay-8683`

## Identity

`e03d47993a3b3e38a37db5a40d70c6adff0cb41a` was missing from the local checkout and was fetched from `origin`. `git bundle verify` then succeeded.

| Check | Observed |
|---|---|
| Bundle ref | `e1c8a449e765ff5d225aecd4a5e6df812e795d5a refs/heads/cursor/nat-modelnet-relay-8683` |
| Bundle prerequisite | `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` |
| Unbundled head | `e1c8a449e765ff5d225aecd4a5e6df812e795d5a` |
| Head parent | `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` |
| Commits on top of parent | 1 |
| Subject | `modelnet: let a NAT host search and acquire through a reverse relay circuit` |
| Diffstat | 16 files, 1317 insertions, 35 deletions |

Parent and head match the report (`Live base: e03d4799…`, `Commit: e1c8a449…`, branch `cursor/nat-modelnet-relay-8683`).

## Report claims

The report claims a loopback reverse-relay search and acquire:

- `contrib/modelnet/e2e-nat-relay-host.sh` on loopback with `-pwcchain=regtest` printed `E2E_NAT_RELAY_HOST PASS`.
- Missing relay fails closed with `RELAY_REQUIRED`.
- NAT host reserved a reverse relay, hosted, and a fetcher `NETWORK` search found the URI.
- `lookupmodelproviders` returned `reachability_kind=relay` with `reservation_id`.
- Fetcher `getmodel FREE_ONLY` retrieved through `path: relay`; SHA-384 matched.
- Outcome: a NAT host can complete search and acquire on the loopback reverse-relay path.
- No live-network traffic.

Those claims match the commit message and the e2e script in the diff.

## Diff is the relay path

Every changed path serves the NAT reverse-relay host, search, or acquire flow:

- `src/modelnet/relay_reserve.{h,cpp}`: `ReserveReverse`, `BTXRELAY1` attach, `RelayCircuitHub`.
- `src/modelnet/helper.cpp` / `helper.h`: NAT host reverse reserve, `ext/relay/poll`, `ext/search/announce`, circuit splice, fetcher `OpenRelayCircuitSession`, retrieve result `path: relay`, `RELAY_REQUIRED`.
- `src/modelnet/provider_route.{h,cpp}`: signed `reservation_id` on relay provider records; loopback relay endpoints allowed.
- `src/modelnet/model_nat.{h,cpp}`: reverse connect skips public dial-back endpoint checks.
- `src/modelnet/catalog.cpp`: advertises `POST /ext/search/announce` and `POST /ext/relay/poll`.
- `src/test/modelnet_conn_tests.cpp`: new case `conn_nat_reverse_relay_circuit`. Suite count is 16, matching the report (parent had 15).
- `contrib/modelnet/e2e-nat-relay-host.sh`: loopback host / relay / fetcher; fetcher peers only the relay; `NETWORK` search; provider lookup; `getmodel FREE_ONLY`; SHA-384 compare.
- Docs: `connectivity.md`, `nat-traversal.md`, `provider-routing.md`, `relay.md`.

No consensus, wallet, BanMan, AddrMan, or HCP files are in the diff.

## Limits of this audit

Tests and the e2e script were not re-run here. The pass is identity, report-claim, and source-diff agreement, not a fresh RelWithDebInfo execution.
