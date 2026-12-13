# modelnet: preserve saved search filters when adding CLI flags

Release source `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. Candidate `5d5dd04e4f26949a72d97a59c0024640a1f1ae31`.

macOS ARM64, CPython 3.9.6, with the real standalone CLI and a simulated helper search contract. The same maintained tests went from 6/8 on baseline to 8/8 on candidate. The saved 45-byte cap selected `tiny` instead of `small`, and the saved GGUF format selected `tiny` instead of `other-format`. Canonical precedence, flag-only queries, fit paging and network query controls passed. The related CLI suite passed all 54 cases.

Run `BTX_MODEL_SCRIPT=/path/to/checkout/contrib/modelnet/btx-model python3 test/util/modelnet_cli_search_test.py -v` with the candidate test file and the stock or candidate CLI. For the adjacent suite run `python3 -m unittest discover -s test/util -p 'modelnet_cli_*_test.py'` from the candidate checkout.

The helper's result ordering and RPC replies were simulated in the search tests. No real helper, public peer, model download, installed archive, Linux or Windows run.

- [stock.log](stock.log)
- [candidate.log](candidate.log)
- [adjacent.log](adjacent.log)
