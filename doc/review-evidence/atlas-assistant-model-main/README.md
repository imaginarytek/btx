# atlas: keep the Local Assistant model selection in sync

Main base `92c2a3dee5506cc10908a860c32967eec6884a00`.

The actual Atlas JavaScript renderer passed all 373 checks with the repair, including seven focused checks that failed on stock. The 366 previously maintained checks passed on stock. A Model B picker change previously sent the draft to simulated Model A. The fix retains the draft until the chosen model matches the observed session and labels the returned model.

Node 24.13.0 on macOS arm64 using the repository DOM stub and simulated native bridge. Installed Atlas, real inference and concurrent native session changes remain outside the evidence.

[assistant-stock.log](assistant-stock.log) · [assistant-stock-suite.log](assistant-stock-suite.log) · [assistant-candidate.log](assistant-candidate.log)
