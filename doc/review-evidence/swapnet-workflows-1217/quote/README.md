# Public SwapNet quote request after a local queue exception

Pinned baseline `92c2a3dee5506cc10908a860c32967eec6884a00`. macOS ARM64, CPython 3.11.14, pytest 9.2.0, SQLite 3.50.4 and cryptography 46.0.4. The real Python market applications, journals and SQLite stores ran together with a simulated transport and chain inventory. The transport callback threw `RuntimeError` on the first queue attempt.

- [Stock with the regression tests](before.log) failed both the directed and relay variants. The public RPC raised before returning its saved request ID. The healthy quote test passed.
- [Focused candidate](after.log) passed all three. Each retry used the original ID and expiry, respected backoff, produced one quote and allocated one maker slot. The taker created no spending reservation.
- [Candidate compatibility controls](controls.log) passed all 63 tests from the market application, standing-offer and public-market files.

Reproduce from the repository root with the regression tests present on both trees: `PYTHONPATH=contrib/swapnet python -m pytest -p no:cacheprovider -vv contrib/swapnet/tests/test_market_application.py -k 'public_quote_request_survives_transient_queue_error or public_offer_becomes_one_requester_bound_quote'`. The broader check also ran `test_standing_public_offers.py` and `test_public_market.py`.

Native transport, the private invite route, quote retry across a process restart and funded settlement remain untested.
