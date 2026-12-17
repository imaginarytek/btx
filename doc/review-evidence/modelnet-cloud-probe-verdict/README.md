# ModelNet CLI cloud test verdict

Current main `92c2a3dee5506cc10908a860c32967eec6884a00`. Candidate `5fddb3124da0f9294e69cf75fb100a604fc6cce9`.

The same private FakeS3 fixture ran on the exact v0.34.18 Linux CPU helper in an
offline Ubuntu 24.04.5 x86-64 guest through Rosetta. The release archive SHA-256 is
`b5e5703e877b0dd162d390eea60ec5c7b58d70059a6943835926b0b1b593e07d`.
The stock CLI in that archive matches the main blob. The candidate runs with the
unchanged released helper. The fixture configured FakeS3 through `setcloudstorage`
and temporarily blocked its disposable file-backed store. It then restored the
original store and retried.

| Case | Native probe | Stock exit and ok | Candidate exit and ok |
| --- | --- | --- | --- |
| Unconfigured | False | 0 / true | 1 / false |
| Healthy | True | 0 / true | 0 / true |
| Configured write failure | False | 0 / true | 1 / false |
| Retry after restoring original store | True | 0 / true | 0 / true |

The nested response retained the original write diagnostic. Ordinary cloud
status remained available. Both helpers stopped cleanly and the disposable
roots were removed. All 55 current-main ModelNet CLI tests passed on macOS ARM64. No rebuild, live S3, or cloud-add wrapper qualification.

- [Stock probe results](stock.json)
- [Candidate probe results](candidate.json)
- [Stock maintained tests](stock-unit.log)
- [Candidate maintained tests](candidate-unit.log)
- [Adjacent CLI test suite](adjacent-unit.log)
