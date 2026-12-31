---
cursor:
  subagentId: "bc-578c7974-869a-5b30-945d-725675096723"
---

# ModelNet funding notice settlement

Live target: `release-0.34.20` `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`.
Worktree: `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723`
Branch: `cursor/model-funding-notice-6723`
Commit: `b23e68575230a94942451bda2950399caa3ddd29`
Not pushed. No pull request.

## Result

The publisher can settle a funded campaign from a signed notice. Before import, `getmodelfundingsettlement` still refuses without refund terms. After the funder exports `exportmodelfundingnotice` and the publisher imports `importmodelfundingnotice`, the publisher observes settlement and builds a claim. The refund private key stays with the funder. The funder still builds and broadcasts a refund after `refund_height`. `automatic_spend_atoms` stays 0.

## Files

- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/wallet/model_funding.h`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/wallet/model_funding.cpp`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/wallet/wallet.h`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/wallet/walletdb.h`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/wallet/walletdb.cpp`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/rpc/modelnet.cpp`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/rpc/client.cpp`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/modelnet/helper.cpp`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/test/fuzz/rpc.cpp`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/src/test/modelnet_funding_tests.cpp`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/test/functional/feature_modelnet_funding_notice.py`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/test/functional/test_runner.py`
- `/home/ubuntu/btx-daily-run/worktrees/fix-funding-notice-6723/doc/modelnet/economics.md`

## Tests

RelWithDebInfo only. OpenSSL 3.5.4.

- `test_btx --run_test=modelnet_funding_tests`: pass, including `model_funding_notice_signature_binds_refund_terms`
- `feature_modelnet_funding_notice.py --descriptors`: pass
- `wallet_modelnet_funding.py --descriptors`: pass
- `feature_modelnet_funding_campaign_quote.py --descriptors`: pass
