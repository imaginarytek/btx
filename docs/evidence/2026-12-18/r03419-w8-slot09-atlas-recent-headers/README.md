# Wave 8 Slot 09: atlas: show recent headers before block bodies arrive

- **Base:** `btxchain/btx@release-0.34.19` (`e59c7227143d72744a8c97571c240b31baa92e0c`)
- **Branch:** `fix/r03419-atlas-show-recent-headers` (`6cb15012c594d40b1eb2275d30dd10c138791cde`)
- **Rescued from:** `btxchain/btx#1298` (Dec 15, 2026)
- **Files changed:** `gui/atlas/crates/atlas-core/src/operations.rs`, `gui/atlas/tests/network-tip-refresh.test.mjs`, `gui/atlas/web/views/network.js`

## Summary

Rebased and re-verified on `release-0.34.19` (`e59c722714`); originally proposed in `#1298` before the `0.34.18` branch-merge sweep. Displays available recent block headers (hash/time, unknown tx count) in Atlas before block bodies arrive and recovers temporary header/hash lookup failures.

## Evidence SHA-256

| File | SHA-256 |
|---|---|
| `before.log` | `e1905d554d7c7a3077cbde5d551939784f89aae7f9aeef913327a4f5a7903b61` |
| `after.log` | `bbce41620833a9f2b80fa4657483c0b14a63e729586e490be46b6d07c524176b` |
| `controls.log` | `abc46bcc7b482ffde6f3526adb8dc92175599eeda66b649999d28d21a41e00a3` |
