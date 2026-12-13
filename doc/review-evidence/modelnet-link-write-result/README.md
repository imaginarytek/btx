# ModelNet share-card export refusal

Original #1179 head `2a985532c134d3408deca6906ca5fdb4beef512c`, verified fast-forward candidate `789d7a88d213986b844939352e8c03b83de98779`. Release-head composition `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a` also tested. The original caller-relative tests and credit remain in [the prior receipt](https://github.com/sunnyriverr/btx/blob/930ccc0656695d470733279794514756166d0ce5/doc/review-evidence/modelnet-link-caller-output/README.md).

The same retained macOS ARM64 helper from `cbf65894` returned `INVALID_PARAMETER` when the explicit destination was an existing ordinary directory. The current release CLI and original PR CLI retried without the destination and exited 0 with no file. The new head and release-head composition returned exit 1 with the original error. The directory contents were unchanged. A valid save produced the expected URI and stdout mode still worked. The helper shut down cleanly in all runs.

The helper's destination guard matches the release source, while its older successful writer predates the current atomic file writer. Maintained Python 3.9.6 checks moved from 13/14 to 14/14. The release composition also passed 14/14. Legacy method-not-found was simulated. No newly built helper, archive, Windows or Linux test.

- [Exact release CLI native baseline](stock-native.json)
- [Original PR CLI native baseline](previous-pr-native.json)
- [Updated PR CLI native result](candidate-native.json)
- [Release-head composition native result](current-composition-native.json)
- [Maintained before checks](previous-pr-units.log)
- [Maintained after checks](candidate-units.log)
- [Maintained checks with current release source](current-composition-units.log)
