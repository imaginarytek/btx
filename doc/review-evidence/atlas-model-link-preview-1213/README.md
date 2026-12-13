# Keep Atlas ModelNet validation aligned with the parsed preview

Tested the actual Atlas app, parser, operation form and JavaScript bridge at `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a` with the maintained DOM stub and simulated Tauri replies. Stock failed two of four scenarios. An edit retained the old preview, and its validation action could put an unparsed value into the form.

The candidate passed all four scenarios. Editing removes the old preview, an old action cannot use an edited value, and reparsing restores the form using the new parsed resource. Opening the form does not send a model request. On explicit Read, the fixture simulates READ_DENIED, verifies the same URI in the preparatory request and returns a simulated cancellation. Peer and unsigned payment preview actions remained covered. All 89 adjacent and all 371 pinned Atlas JavaScript checks passed on macOS ARM64 and Node 24.13.0.

Run `node --test gui/atlas/tests/model-link-preview.test.mjs` with the candidate test on both source trees. A native desktop, operating-system confirmation, real node and model execution were outside the test.

[Stock verdict](before.log) · [Candidate verdict](after.log) · [Adjacent summary](adjacent.log) · [Pinned suite summary](full.log)
