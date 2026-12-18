# Review Evidence: SwapNet non-canonical IPv4 rejection in invitations and directory contacts

- **Baseline:** `btxchain/btx@main` (`92c2a3dee5506cc10908a860c32967eec6884a00`)
- **Candidate commit:** `73d6abbbb2cf0f5b61c864988183a87d02ccef18` (`fix/swapnet-reject-noncanonical-ipv4-endpoints`)
- **Environment:** Ubuntu 24.04 x86-64, Python 3.12.16, pytest 9.2.0, cryptography 50.0.2, SQLite 3.45.1

## Commands & Raw Logs

1. **Before (stock `92c2a3de` + regression tests):**
   `pytest -v tests/test_public_market.py tests/test_directory_reference.py -k "test_invitation_rejects_noncanonical_ipv4_literals or test_directory_rejects_hex_and_numeric_tld_hosts"`
   - Raw output: [before.log](./before.log) (`26 failed` across shorthand/octal/hex IPv4 invitation and hex/numeric-TLD directory cases)
2. **After (candidate `73d6abbbb2cf0f5b61c864988183a87d02ccef18`):**
   `pytest -v tests/test_public_market.py tests/test_directory_reference.py -k "test_invitation_rejects_noncanonical_ipv4_literals or test_directory_rejects_hex_and_numeric_tld_hosts"`
   - Raw output: [after.log](./after.log) (`2 passed, 30 deselected, 29 subtests passed in 0.51s`)
3. **Controls (candidate `73d6abbbb2cf0f5b61c864988183a87d02ccef18`):**
   `pytest -q tests/test_public_market.py tests/test_directory_reference.py tests/test_directory_row_retention.py`
   - Raw output: [controls.log](./controls.log) (`55 passed, 29 subtests passed in 17.01s`)
