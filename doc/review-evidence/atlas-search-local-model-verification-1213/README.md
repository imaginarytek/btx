# Atlas search local verification

On `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`, the native search reply maps local catalogue byte verification to `local.downloaded` and incompleteness to `local.partial`. Atlas displayed blank status in results and incorrectly showed a verified installed result as incomplete or unknown in the details.

The identical DOM fixture passed 2/4 on stock and 4/4 on the candidate. Verified and partial local hits display their corresponding status. Absent or malformed local flags and remote availability cannot confer a verified-local badge. Raw details, model identifiers, existing catalogue/legacy presentation and the network-search review handoff were preserved. Adjacent checks passed 33/33 and the pinned Atlas JavaScript suite passed 370/370.

Actual Models renderer with the DOM fixture and simulated helper replies, Node 24.13.0 on macOS ARM64. Run `node --test gui/atlas/tests/model-search-local-verification.test.mjs` from the source root using the same test in both trees. Native Atlas, live search and real model verification were outside this run.

[Stock verdict](before.log) · [Candidate verdict](after.log) · [Adjacent summary](adjacent.log) · [Pinned suite summary](full.log)
