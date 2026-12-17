# Standing SwapNet offer renewal after a failed SQLite link update

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. macOS ARM64, CPython 3.11.14, pytest 9.2.0, SQLite 3.50.4 and cryptography 46.0.4. The real Python market applications, journals and SQLite stores ran together with simulated transport, clock and inventory. A temporary SQLite trigger rejected the standing offer ID update only. The maker database was closed and reopened before the normal retry and withdrawal.

- [Stock with the regression test](before.log) left one untracked offer after reopening. One live offer remained in both maker and taker views after withdrawal by the original ID. All 27 existing standing-offer controls passed.
- [Focused candidate](after.log) passed all 28. The failed transaction left zero untracked offers. Retry saved one linked successor and withdrawal left zero live offers on each side.
- [Candidate compatibility controls](controls.log) passed all 62 tests from the market application, standing-offer and public-market files.

Reproduce from the repository root with the regression test present on both trees: `PYTHONPATH=contrib/swapnet python -m pytest -p no:cacheprovider -vv contrib/swapnet/tests/test_standing_public_offers.py`. The broader check also ran `test_market_application.py` and `test_public_market.py`.

Initial standing registration under a failed write, daemon restart and native networking, and funded settlement remain untested.
