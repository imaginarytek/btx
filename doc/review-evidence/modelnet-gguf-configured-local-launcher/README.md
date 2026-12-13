# Configured local GGUF launcher

The standalone adapter failed to launch a configured executable that was present and executable in its working directory. With that directory outside `PATH`, stock returned exit 2 with `Errno 2` and `generated:false`. The candidate ran the same executable and returned `generated:true` and the exact text `offline fixture completion`.

The change makes the checked filename absolute before selecting and launching the backend. It preserves symlink spelling, so the optional `llama-completion` companion is still looked up beside the configured path.

## Matched check

- Release source `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. Stock adapter Git blob `0627d4534eca25e116e12b883a8e577132086796`.
- macOS ARM64 and CPython 3.12.12. The new test invokes the real Python adapter in a disposable working directory. A small local shell executable supplies deterministic output. Its working directory is outside `PATH`.
- Stock passed six of seven. The new launcher case was the sole failure. The candidate passed all seven. Existing controls cover absolute and custom launchers, automatic and explicit companion selection, backend failure, first-shard selection, and refusal when the first shard is missing.
- Both trees used byte-identical test files. The stock traceback's checkout path is written relative to the run directory.

| Record | SHA-256 |
| --- | --- |
| Matched `test_generate_local.py` | `e97f80b898b863a63d3411f2658455c9c1a708514eeb05529be4a86a0e6e632c` |
| Candidate `generate_local.py` | `5c16915867911bb073847fb58eca08f0a346d1935b217609cf383f65a779a37a` |
| [Stock log](before.log) | `df04877d51e3a3d5c31dc5bdb3ef098880e1a89fd0532378a5fbc4ac6ea8ba61` |
| [Candidate log](after.log) | `f261f16e3daeaae99869dcaec94c3581f8a175dbe6e23815084254c3cdaf12d8` |

The adapter subprocess and scratch launcher ran. Native `btx-modeld`, actual llama.cpp and model inference, packaged installs, and other platforms were outside this check.

Run the matched suite from the checkout root with `python3 -B contrib/modelnet/test_generate_local.py -v`.
