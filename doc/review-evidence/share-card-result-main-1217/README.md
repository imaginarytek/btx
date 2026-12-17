# Explicit ModelNet share-card export

Base: `92c2a3dee5506cc10908a860c32967eec6884a00`. Candidate: `61c2e91ff12fce99349189bb18b6fe768386075a`.

macOS ARM64, Python 3.9.6. The same 14 CLI tests had five assertion failures on current main and all passed on the candidate. The controls cover stdout, absolute output and genuine older-helper fallback. The fixture simulates RPC and writes ordinary files from a separate working directory.

No new full helper, packaged CLI or cross-platform run for this patch. The [prior native refusal check](https://github.com/btxchain/btx/pull/1179) used a retained older helper.

- [Baseline test output](stock.log)
- [Candidate test output](candidate.log)
