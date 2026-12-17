# Release checklist verdict

Base: `92c2a3dee5506cc10908a860c32967eec6884a00`. Candidate: `bfced9f74b47fff033b9823b527c5a17c2eba1a4`.

macOS ARM64 with system Bash 3.2 and Python 3.9.6. The same three-case fixture saw false green JSON and exit 0 on stock for both negative cases. The candidate reported failed JSON and exit 1 for both. The successful case and cleanup passed on both.

The fixture uses scripted command responses. No real daemon, native mining, Linux run or full production-readiness checklist.

- [Baseline test output](stock.log)
- [Candidate test output](candidate.log)
