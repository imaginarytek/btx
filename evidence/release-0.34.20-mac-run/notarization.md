# macOS notarization

Notarization was not done.

Issue 1449 stays open. The `v0.34.20` notes say the macOS archive is ad-hoc signed and not notarized. The maintainer comment on 2026-12-31 says the same. Notarization needs an Apple signing identity. This run had no signing identity.

Do not treat the local macOS archive or the published Apple Silicon archive as notarized.
