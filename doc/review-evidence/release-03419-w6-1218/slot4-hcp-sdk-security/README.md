# Wave 6 Slot 4 — HCP Python SDK path segment validation & redirect blocking
- Target base: `btxchain/btx@release-0.34.19` (`e59c722714`)
- Branch: `fix/r03419-hcp-sdk-path-traversal-redirect` (`43853db2`)
- `before.log`: Base `btx_hcp.py` interpolated unvalidated path IDs and followed HTTP 3xx redirects with `Authorization`/`DPoP` headers.
- `after.log`: Full `contrib/modelnet/hcp-sdk/python` unittest suite (13/13 OK, including traversal & 302 redirect tests) + `mcp_wrapper.py` self-check PASS.
- `controls.log`: Diff stat + `test_adapters.py` (10/10 OK) + `test_body_id.py` OK.
