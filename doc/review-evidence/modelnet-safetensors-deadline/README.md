# SafeTensors native supervisor deadline

Release base `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. Candidate `30e60dc32e8b81cf1131bf3294cdb1ea6a8e44fe`. macOS ARM64 and Apple Clang, with source-matched POSIX process utilities and UniValue.

The exact stock supervisor completed a 3-second stand-in in 3.161 s with a 1-second setting. The exact candidate supervisor returned a timeout in 1.025 s. Its child PID was gone and a retry in the same supervisor process completed in 156 ms on the same checkout. The unset and non-SafeTensors controls still completed their 3-second requests. A malformed setting never started an adapter, and both sides enforced the existing output cap.

This is a native component run of the exact production supervisor functions. No newly linked helper RPC, installed archive, Linux parent-death runtime, Windows, GPU or real-model timeout was tested.

For reproduction, use the pinned base and candidate source files and a compatible POSIX build configuration. Run `python3 extract.py <path-to-helper.cpp> <side>-runner.cpp <stock-or-candidate>`. Compile the output with Clang C++20, the pinned source include directories, `src/util/subprocess.cpp` and the UniValue library. Then run `python3 run.py <stock-or-candidate>` beside the compiled runner. Expect exit 1 for stock and 0 for candidate.

- [Stock supervisor verdicts](stock-final.json)
- [Candidate supervisor verdicts](candidate-final.json)
- [Exact supervisor extraction and test entry point](extract.py)
- [Subprocess and same-process retry checks](run.py)
