# ModelNet stop-serving target

Exact `release-0.34.18` at `7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a`. The same matching fixtures ran on stock and the patch with macOS ARM64 and Python 3.12.12. From the checkout root:

```sh
python3 -B test/util/modelnet_cli_argv_test.py -v
```

The real CLI received simulated helper replies for two local replicas. On stock, a shared alias cleared the first replica's pin and seed when the helper preferred it, when an injected typed alias refusal made the CLI retry the first ID, and when the legacy fallback split the action. Stock also changed a replica when the catalogue read failed or a name came only from bounded search. The candidate refused each of those five cases before issuing a write. Both simulated replicas stayed pinned and seeding.

Unique local names and explicit IDs/URIs still target their intended replica. The legacy fallback uses that same ID in both requests. A caller with an explicit ID can proceed during an unavailable catalogue read. The 15 candidate test methods passed, with five expected failures reported among the same methods and subcases on stock.

[Stock log](before.log) · [Candidate log](after.log)

The native resolver can prefer a local match. The typed refusal is a separate simulated control. These checks exercised the actual CLI argument and reply handling, not a live helper, actual replicas, or catalog persistence. A search-only display name now needs an explicit model ID or URI.
