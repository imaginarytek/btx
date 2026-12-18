# Evidence: computenet buyer uptime bounds, usage-chain validation, and zero-atom acceptance

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `544a6df2692b4b49531e53018dbf31b1c2ef2baa`
- Environment: Linux x86_64, Python 3.12
- `before.log`: `test_buyer` on stock `buyer.py` fails exit 1 on 30-day monotonic timestamps (`window_end_ns is outside the pinned bound`), zero-atom acceptance (`NotObserved: accepted obligation`), and 3 usage-chain tampering cases (`foreign_intermediate_signer`, `active_ms_rollback`, `overlapping_window`)
- `after.log`: all 3 targeted regression tests pass 3/3
- `controls.log`: full `contrib/computenet/tests` unittest suite passes (51 tests OK)
