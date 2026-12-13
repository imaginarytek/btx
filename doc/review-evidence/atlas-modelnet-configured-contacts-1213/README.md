# Atlas configured ModelNet contacts

The native helper on `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a` returns configured endpoints as strings in the `peers` array. Models and Swarms dropped these endpoints from their tables even though the raw reply contained them.

The same renderer test passed 4/7 on stock and 7/7 on the candidate. Both actual Atlas tables now show the exact endpoints labelled as configured contacts. Legacy object rows, true emptiness, read failure, the row cap and the raw live observation data stayed intact. The adapter adds no connection state or peer ID to a configured contact.

macOS ARM64 and Node 24.13.0. The actual JavaScript views used the shared DOM stub and simulated helper replies. Passed 44 adjacent checks and all 373 verified tests from the pinned Atlas JavaScript roster plus this regression.

Run `node --test gui/atlas/tests/model-peer-contacts.test.mjs` using the candidate test in both trees. Native Atlas and actual peer connections were outside the run.

[Stock verdict](before.log) · [Candidate verdict](after.log) · [Adjacent summary](adjacent.log) · [Pinned suite summary](full.log)
