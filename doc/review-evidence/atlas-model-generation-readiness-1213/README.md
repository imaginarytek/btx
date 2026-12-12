# Atlas Models local-generation readiness

On exact base `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`, the actual Models renderer and Store kept showing an old host profile when a new one arrived. With the same patch regression test in both trees, stock passed 1/5 cases and the candidate passed 5/5. The open page followed readiness, cleared unavailable state and ignored a stale initial result. Initial direct and disconnected behavior passed.

Node 24.13.0 on macOS ARM64. The renderer used the maintained DOM stub and synthetic native-shaped replies. The adjacent renderer tests passed 31/31 and all 371 Atlas JavaScript tests passed.

Run `node --test tests/model-host-profile-observation.test.mjs` from `gui/atlas` on both trees, with the candidate test in each. Real desktop, helper restart and live generation remain outside this evidence.

[Stock verdict](before.log) · [Candidate verdict](after.log) · [Adjacent summary](adjacent.log) · [Suite summary](full.log)
