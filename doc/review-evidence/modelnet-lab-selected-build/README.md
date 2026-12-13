# Selected ModelNet build in the release smoke suite

The tested base is `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. macOS arm64 Bash 3.2.57 and Python 3.15.2 ran the actual suite launchers and smoke scripts with local marker executables, scratch directories and stubbed prerequisite stages.

| Boundary | Stock | Candidate |
| --- | --- | --- |
| Selected helper reaches the local RPC smoke | 1/5 | 5/5 |
| Selected preview reaches the nested GUI URI smoke | 2/6 | 6/6 |

The stock launcher could start a stale helper or preview, or reject a valid selected build when the legacy binary was absent. It could also use a legacy helper when the explicit helper path was invalid. The repaired stage reports that missing explicit helper. Healthy default behavior and BIN_DIR-only GUI selection remain covered. The URI probe checks the exact launched executable and first refusal, with incomplete mock output to stop before desktop installation.

[Helper stock](stock.log) · [Helper candidate](candidate.log) · [GUI URI stock](stock-uri.log) · [GUI URI candidate](candidate-uri.log) · [Helper fixture](qualifier.py) · [URI fixture](uri_qualifier.py)

Run `python3 -B qualifier.py <source-root>` and `python3 -B uri_qualifier.py <source-root>` against a stock or candidate source checkout. Each fixture copies just its shell launchers into a temporary directory. Both exit 1 on the stock source and 0 on the candidate. Missing-preview and missing-helper records from stock are deliberate fixture cases. The URI marker intentionally omits later output fields or returns the refusal sentinel, so the real smoke stops before desktop registration.

No full suite, native ModelNet helper, Qt build or installed Linux handler was exercised. The later direct OS-handler step from #1355 is unchanged. Parallel runner applicability follows from the source handoff and was not executed.
