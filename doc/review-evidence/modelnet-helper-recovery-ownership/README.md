# docs: use the right owner to recover the ModelNet helper

Release source `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. Candidate `8dddc7d642dca1d7a43950b29d373ac982246970`.

macOS ARM64, CPython 3.9.6. One identical offline source-to-document check went from 0/4 to 4/4. The rest of the guide was byte-identical. The existing [packaged restart receipt](https://github.com/btxchain/btx/pull/714#issuecomment-7100196481) separately verifies owner behavior on an older Linux CPU archive.

The logs come from `python3 check-guide.py PATH_TO_RECOVERY_MD` on stock and candidate. The offline check uses release SHA-verified copies of src/init.cpp, src/modelnet/supervisor.cpp, src/rpc/modelnet.cpp, doc/init.md, contrib/modelnet/btx-model, and share/examples/modelnet.conf.example.

No native restart, installed archive test or runtime behavior test ran at this release head.

- [stock.log](stock.log)
- [candidate.log](candidate.log)
- [check-guide.py](check-guide.py)
