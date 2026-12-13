# ModelNet CLI preview of a saved card

On macOS arm64 with Python 3.15 and retained native btx-modeld v0.35.0rc1 from cbf65894 (SHA-256 ec92facce2c381daa59c4ddabafc9d3f7a7d69d2b44279c3014df50712acf200), the release CLI at 7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a showed the helper-directory model for a caller-relative card when both directories had cards under the same name. Its suggested retrieval action still named the caller's model. The candidate kept the caller's URI, digest and suggested retrieval action aligned.

| Check | Stock | Candidate |
| --- | --- | --- |
| Relative card with another card of the same name in the helper cwd | Wrong model in preview | Caller model throughout |
| Relative card absent from helper cwd, absolute path, direct URI, pasted text and stdin | 5/5 | 5/5 |
| Preview-only, no-network and zero-automatic-spend flags | All preserved | All preserved |

[Stock native log](stock-native.log) · [Candidate native log](candidate-native.log) · [Native fixture](native_preview.py) · [Unit regression on stock](stock-regression.log) · [Candidate open suite](candidate-unit.log) · [Adjacent CLI path suite](candidate-paths.log)

The fixture accepts a frontend snapshot name and the retained executable's absolute path. To reproduce from this layout, place the tested frontends at `stock/contrib/modelnet/btx-model` and `candidate/contrib/modelnet/btx-model` beside the fixture. Run `python3 -B native_preview.py stock /path/to/retained/btx-modeld` (expected exit 1), then the same command with `candidate` (expected exit 0). The fixture creates its own temp directories and Unix socket. It exits the helper and removes the temp files. The candidate passed all seven mocked open tests and five adjacent path tests. The newly strengthened regression failed on the stock preview URI. Legacy method fallback was simulated.

The native helper predates the tested frontend base. No fresh daemon build, packaged install, network retrieval, inference, wallet use, Linux or Windows runtime was tested.
