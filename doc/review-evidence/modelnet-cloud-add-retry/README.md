# ModelNet cloud setup and retry

Base `92c2a3dee5506cc10908a860c32967eec6884a00`. CLI candidate `9573af9cbd951e1989238dbfbece502a141e367b`. Both cases used the same shipped
v0.34.18 Linux CPU helper (`e650a5186e5ba8caf7bd7f7ea88bed13eb6117af0168dd030dbc99026e41e65e`) in an offline
Ubuntu 24.04.5 x86-64 guest with Rosetta. The archive SHA-256 is
`b5e5703e877b0dd162d390eea60ec5c7b58d70059a6943835926b0b1b593e07d`.
The stock CLI came directly from the release archive.

The same disposable FakeS3 fixture showed that an omitted operation key leaves
the helper unconfigured and the shipped CLI exits 1. The native request passed
with just the key added. The candidate CLI applied a normal setup without an
extra flag. An identical explicit-key retry returned the same reply and retained
both files' SHA-256, inode and modification time. Modified configuration with
the reused key was rejected, and a new key or fresh default invocation applied
a new configuration. Both helpers stopped cleanly. Live S3, native x86-64 hardware,
Windows and replay across a helper restart were outside the run.

To reconstruct the fixture, use a disposable offline Ubuntu guest, the exact
unpacked Linux CPU archive, the chosen CLI source, and the two Python files in
this directory. Use Python 3 and a private writable results path.

```sh
python3 -B cloud-add.py /path/to/btx-0.34.18 /path/to/btx-model /path/to/results
```

The stock run should exit 1 and the patched run should exit 0. This command
creates synthetic local credentials and runs only FakeS3.

- [Stock result](stock.json) and [candidate result](candidate.json)
- [Fixture](cloud-add.py) and [helper adapter](helpers.py)
- [Stock regression](stock-unit.log) and [passing regression](candidate-unit.log)
- [54 CLI tests](adjacent-unit.log) and [58 with #1461](composed-unit.log)
