# Evidence: computenet mailbox cross-provider Usage isolation

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `ddd757c7a1edc8a715e6a933978c587cfc0a29e2`
- Environment: Linux x86_64, OpenSSL 3.5.0, standalone `src/computenet` CMake build
- `before.log`: `computenet_mailbox_tests` on stock `src/computenet/mailbox.cpp` fails `cross_provider_usage_isolation` because a spoofed `Kind::Usage` from a different provider is accepted into the immutable journal (exit 1)
- `after.log`: `computenet_mailbox_tests` passes 12/12 (rejects cross-provider spoof with `Conflict`, preserves `ReceiptHistory()` and `HistoryPage` across restart)
- `controls.log`: full standalone ComputeNet CTest passes 12/12
