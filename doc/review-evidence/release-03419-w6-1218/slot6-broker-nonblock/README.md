# Wave 6 Slot 6 — Non-blocking sockets in `shared_p2p/broker.h`
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-shared-p2p-broker-nonblock` (`8d2e01d6`)
- `before.log`: Base `Transfer()` used blocking `send`/`recv` without `O_NONBLOCK`/`MSG_DONTWAIT`/`EWOULDBLOCK`.
- `after.log`: `contrib/shared_p2p` CTest 4/4 PASSED (including stalled partial-frame peer recovery test in `shared_p2p_broker`).
- `controls.log`: CMake configure and Ninja build log for `contrib/shared_p2p`.
