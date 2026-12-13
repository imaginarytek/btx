# Atlas Local Assistant active model

The exact stock frontend at `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a` sent the question under its earlier Model A session even though the picker showed Model B. The candidate leaves the draft in place until the selected model matches the active session. The answer includes the native reply's model identity.

| Qualification | Stock | Candidate |
| --- | --- | --- |
| Existing Atlas JavaScript test suite | 366/366 | 366/366 |
| New assistant correctness cases | 0/7 | 7/7 |

The seven paired cases check the selected model handoff, resuming an existing matching session, delayed and declined replacements, revocation, delayed response provenance, and a failed status read with subsequent recovery. The stock mismatch is visible as the model and question actually supplied to the simulated generation backend, rather than only a missing text label.

[Stock assistant results](stock.log) · [Candidate assistant results](candidate.log) · [Existing stock suite](stock-suite.log) · [Candidate suite with new assertions](candidate-suite.log)

Node 24.13.0 on macOS arm64, running the actual JavaScript renderer with the repository DOM stub and a simulated `atlas_agent` bridge. From the repository root run `node --test gui/atlas/tests/model-assistant-selection.test.mjs` and `node --test gui/atlas/tests/*.test.mjs`. For the stock paired comparison copy only the new test file into the pinned stock checkout. The published logs normalize trailing whitespace and remove local working-directory prefixes.

No installed Atlas, native approval window, model execution or concurrent native connection changes were exercised. Session state displayed by the renderer is the last native observation from that panel. Native session rules are unchanged.
