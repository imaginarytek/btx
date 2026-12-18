# Wave 7 Slot 01: swapnet: bound concurrent handshakes on PrivateRouter listeners

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-private-router-handshake-dos` (`c03d5752a57af266f5e9ed44e972954e58fe7349`)
- **Files changed:** `src/cryptocore/tests/swapnet_private_tests.cpp`, `src/swapnet/private_router.cpp`

## Summary

Prevents silent unauthenticated TCP probes from starving an enrolled SwapNet peer's handshake by accepting up to 8 concurrent pending handshakes per listening peer, increasing the listen backlog from 4 to 16, removing the 1s sleep on listener session teardown/probe rejection, serializing per-peer enrollment refresh, and shutting down pending/ready handshake sockets in `Stop()`.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `5662d95eb3b2d6a785de475ad5e70778dd908725f275f429a29665c34bf653e8` |
| `after.log` | `cb5209f6b2e01183a7759a1bba6b37380faf0f906415c92fb4e1e5d78cfdb4fb` |
| `controls.log` | `ab13286edfd9b7ceca857281e89ba3ab37e8a6e185274123abe18841fb8ede38` |
