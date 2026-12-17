# Restore the previous BTX launcher after a failed cold start

Base `92c2a3dee5506cc10908a860c32967eec6884a00`, macOS ARM64, Python 3.12.12 and system Bash. The current installer switched its public launcher to the candidate. When the requested cold start reached and failed its RPC health probe, the installer exited with the failed release still selected.

The same test with the fix returned the public CLI to the usable previous release, stopped the tracked unhealthy candidate, and kept the previous daemon stopped. The healthy cold-start and running-node rollback controls passed on both sides. The harness ran real temporary processes and the real installer. Build, signature and chain RPC replies were fixture responses. The scratch-only runner used a 2 GiB minimum for its stub build. No native BTX upgrade was run.

The exact regression is `test_failed_cold_start_keeps_previous_installation` in `test/functional/feature_autoupdate_installer.py`. The passed controls are `test_initially_stopped_node` and `test_rollback_stops_the_release_that_failed_its_probe`.

[Stock log](before.log) · [Candidate log](after.log)
