# SwapNet qualification restart executable

Tested on `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a` and with the fix, on macOS arm64, Python 3.11.14, pytest 9.2.0. The same regression and control tests ran in both trees.

- Stock accepted a different configured launcher for either participant and made eight RPC calls in each case. It also reported a simulated restart PASS after the candidate bytes had changed, used the alias path for launch, and started the simulated refund with the wrong launcher.
- The patch rejects either wrong path before RPC, stops before shutdown if the candidate is already different, and refuses to spawn if bytes change during shutdown. A separate-directory alias launches through the verified candidate path. The refund case refuses a bad launcher before the simulated trade starts.
- Stock had 50 passes and six expected regression failures. The candidate had 54 passes and 17 passing subtests. The matching group excluded four socket-bind controls after the environment refused a loopback bind. Settlement-only, legacy receipt, successful restart and scheduled refund controls ran.

[Stock verdicts](before.log) · [Candidate verdicts](after.log)

The runner, configuration, report and filesystem paths are real. RPCs and process outcomes were simulated. The test verifies the configured launcher file at those checks. It does not identify processes already running, fingerprint files a wrapper loads, or establish native settlement, refund or archive qualification.

Matched command from each checkout, with the same added regression used in both:

```sh
PYTHONDONTWRITEBYTECODE=1 PYTHONPATH=contrib/swapnet python3 -m pytest -q -p no:cacheprovider -rP \
  -k 'not lab_up_checks_only_ports_it_will_bind' \
  contrib/swapnet/tests/test_live_market_restart.py \
  contrib/swapnet/tests/test_live_market_runner.py \
  contrib/swapnet/tests/test_qualification_lab.py
```
