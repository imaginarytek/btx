# modelnet: report failed setup and pin reads from the CLI

Main base `92c2a3dee5506cc10908a860c32967eec6884a00`.

Actual Python CLI entry points on macOS arm64, Python 3.15.2 with simulated helper replies. Stock had seven failing assertions across four of eight tests. Candidate passed all eight. The adjacent open and paths suites passed 11 tests. The eight focused cases also passed with the pending #1453, #1456 and #1461 patches applied together.

The helper replies were simulated. This establishes CLI output and exit status. A shipped helper and installed runtime were outside the test.

[stock.log](stock.log) · [candidate.log](candidate.log) · [adjacent-open.log](adjacent-open.log) · [adjacent-paths.log](adjacent-paths.log) · [composed.log](composed.log)
