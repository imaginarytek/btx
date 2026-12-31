# NAT traversal (model plane)

This source is **0.34.20**. v0.34.20 is the shipped release. `v0.34.19` is the previous shipped release. Consensus is unchanged. `automatic_spend_atoms` stays `"0"`.

`AttemptModelPortMap` uses existing BTX PCP/NAT-PMP (`common/pcp.h`) on
the **model** listen port only (default 29447).

Never mapped: wallet RPC, monetary RPC, hidden attestor endpoints.

Rules:

- do not block `btxd`/helper startup waiting for a gateway
- map only when `btxd`'s `-natpmp` is on (`-proxy` and `-listen=0` turn it
  off); otherwise `btxd` passes `-modelnatpmp=0` to its helper
- renew before expiry (`MappingRenewalDue`)
- delete owned mappings on shutdown
- mapping success still requires reachability proof before
  `advertised_host`

IPv6 global addresses are preferred when **dial-back** proves them.
An interface having a `2000::/3` address is not sufficient.

**This build.** A host that is not publicly reachable keeps `advertised_host` false. With `-modelhost` and a reachable `-modelrelay` peer it reserves a reverse circuit, announces search records to that relay, and accepts acquire over the inner PQ1 session. Without a reachable relay, network info reports `RELAY_REQUIRED`.
