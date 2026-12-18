# Evidence: computenet worker Monitor() unsigned monotonic underflow fix

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `a094b65b9ccc81a7fde47d10ec82a203f460fdfb`
- Environment: Linux x86_64, OpenSSL 3.5.0, standalone `src/computenet` CMake build with live `btx-computed` workers
- `before.log`: `computenet_worker_tests` on stock `controller.cpp` fails `resource_governor_revocation_stops_active_work` because `now - e->cancel_ns` underflows `uint64_t` and immediately `SIGKILL`s the worker (`child_exit_code == 137`) instead of allowing the 100ms graceful drain
- `after.log`: `computenet_worker_tests` passes 24/24 (`child_exit_code == 0`)
- `controls.log`: full standalone ComputeNet CTest passes 12/12
