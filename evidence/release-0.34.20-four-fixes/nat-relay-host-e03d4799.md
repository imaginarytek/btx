---
cursor:
  subagentId: "bc-d3c58b6a-6fb3-5b0e-8247-bf68c3ff8683"
---

# NAT ModelNet host reverse relay — local commit

Live base: `e03d47993a3b3e38a37db5a40d70c6adff0cb41a` (`release-0.34.20`).
Branch: `cursor/nat-modelnet-relay-8683` (local only; not pushed; no PR).
Commit: `e1c8a449e765ff5d225aecd4a5e6df812e795d5a`

## Build

RelWithDebInfo, `WITH_MODELNET=ON`, OpenSSL 3.5.4. Never Release.
`btx-modeld` and `test_btx` linked at 11:57 UTC (21:57 AEST).

## Tests

- `test_btx --run_test=modelnet_conn_tests`: 16 cases, no errors.
- `contrib/modelnet/e2e-nat-relay-host.sh` (loopback, `-pwcchain=regtest`): `E2E_NAT_RELAY_HOST PASS`.
  - Missing relay: `RELAY_REQUIRED`.
  - NAT host reserved reverse relay, hosted, fetcher NETWORK search found the URI.
  - `lookupmodelproviders` returned `reachability_kind=relay` with `reservation_id`.
  - Fetcher `getmodel FREE_ONLY` retrieved through `path: relay`; SHA-384 matched.

## Outcome

A NAT host can complete search and acquire on the loopback reverse-relay path.
No live-network traffic. No push. No PR.
