# Evidence: swapnet PQ wallet_sig and BTXCCPUB1 signature bounds

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `cad47435a2496c87dd08c2b3ce4f7c2e1db8fb7b`
- Environment: Linux x86_64, OpenSSL 3.5.0, Python 3.12
- `before.log`: stock `src/swapnet/node.cpp:431` (`wallet_sig.size()>512`) + `test_pq_signature_bounds` against stock `contrib/swapnet` (fails exit 1 on 18,084-char SLH-DSA-128s `BTXCCPUB1:` signature)
- `after.log`: modified `src/swapnet/node.cpp` compiles cleanly (`COMPILE_OK`) + `test_pq_signature_bounds` passes 3/3
- `controls.log`: SwapNet Python test suite passes 96/96
