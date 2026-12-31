---
cursor:
  subagentId: "bc-d7d9f061-b063-51ec-b94f-5b433e673feb"
---

# SwapNet undeployed HTLC operator error

Local commit only. No push, pull request, contract deployment, spend, or broadcast.

## Target

- Work tree: `release-0.34.20` `e03d47993a3b3e38a37db5a40d70c6adff0cb41a`
- Branch: `cursor/swapnet-undeployed-htlc-3feb`
- Commit: `aeb9694c72194875ed653f4c82fc225fd11cefcf`
- Worktree: `/tmp/btx-swapnet-htlc/live`
- Shared checkout `/agent/repos/btx` was left on fork `main`
- No second commit was needed after the RelWithDebInfo build

## Failure

Issue [#1064](https://github.com/btxchain/btx/issues/1064). The pinned CREATE2 address `0x944c528f2e206a93ceb32b4723cd25daa8f303ef` is unchanged. The release still does not send the creation transaction and does not appoint a deployer.

Read-only `eth_getCode` on 2026-12-31 about 20:50 Australia/Brisbane:

- Ethereum `https://cloudflare-eth.com/` block `0x1982b25`: HTLC `0x`, proxy 69 bytes
- BNB Smart Chain `https://bsc-dataseed.binance.org` block `0x87f11d2`: HTLC `0x`, proxy 69 bytes

Native ETH and BNB swaps still cannot start on those public chains. Source cannot deploy that contract. The source fix is a clear fail-closed operator error, documentation of the missing public-chain deployment, and a test.

## Frozen sources

- `/tmp/btx-swapnet-htlc/live/contrib/swapnet/swapnet/embedded.py` is checked in. It is the native Host entry point. It does not contain the HTLC runtime check and did not need an edit for `CONTRACT_UNDEPLOYED`.
- The node ships frozen SwapNet sources from a generated header. `cmake/SwapNet.cmake` writes `swapnet-generated/swapnet/frozen_sources.h` at build time from `contrib/swapnet/swapnet/*.py`. That header is not checked into this tree.

## Change

Empty runtime at the configured HTLC address now fails with `CONTRACT_UNDEPLOYED` and an operator message. Foreign runtime still fails with `CONTRACT_CODE`. `listswapassets` (and therefore `getswapreadiness`) now includes `message` when an asset is not ready.

Files:

- `/tmp/btx-swapnet-htlc/live/contrib/swapnet/swapnet/evm.py`
- `/tmp/btx-swapnet-htlc/live/contrib/swapnet/swapnet/application.py`
- `/tmp/btx-swapnet-htlc/live/contrib/swapnet/tests/test_evm_undeployed_contract.py`
- `/tmp/btx-swapnet-htlc/live/doc/swapnet/OPERATIONS.md`
- `/tmp/btx-swapnet-htlc/live/doc/swapnet/RPC.md`

## RelWithDebInfo

Installed the missing packages this tree needed: `ninja-build`, `libevent-dev`, `libssl-dev`, `libsqlite3-dev`, `python3-dev`, `libboost-dev`, `libzmq3-dev`, and `libstdc++-14-dev` so `/usr/bin/c++` (Clang 18) can find `<cstdint>`. Distro OpenSSL is 3.0.13. Default `WITH_MODELNET=ON` needs OpenSSL 3.5+, so OpenSSL 3.5.9 was built into `$HOME/.local/opt/openssl-3.5`.

Configure and build, never Release:

```
cmake -S /tmp/btx-swapnet-htlc/live -B /tmp/btx-swapnet-htlc/build-relwithdebinfo -G Ninja \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo -DBUILD_GUI=OFF -DBUILD_BENCH=OFF -DBUILD_TESTS=OFF \
  -DWITH_MODELNET=ON \
  -DOPENSSL_ROOT_DIR=$HOME/.local/opt/openssl-3.5 \
  -DOPENSSL_SSL_LIBRARY=$HOME/.local/opt/openssl-3.5/lib/libssl.so \
  -DOPENSSL_CRYPTO_LIBRARY=$HOME/.local/opt/openssl-3.5/lib/libcrypto.so
cmake --build /tmp/btx-swapnet-htlc/build-relwithdebinfo --target btxd btx-cli -j2
```

Result: `CMAKE_BUILD_TYPE=RelWithDebInfo`. C++ flags are `-O2 -g -std=c++20` with no `NDEBUG`. `btxd --version` reports `v0.34.20`. Build finished 2026-12-31 21:29 Australia/Brisbane.

Proof the built node embeds the new path:

- Generated `/tmp/btx-swapnet-htlc/build-relwithdebinfo/src/swapnet-generated/swapnet/frozen_sources.h` contains `CONTRACT_UNDEPLOYED` and `does not appoint a deployer`.
- `/tmp/btx-swapnet-htlc/build-relwithdebinfo/bin/btxd` contains `CONTRACT_UNDEPLOYED` once.

## Tests

```
cd /tmp/btx-swapnet-htlc/live/contrib/swapnet
python3 -m pytest tests/test_evm_undeployed_contract.py tests/test_evm_check_cache.py tests/test_bitcoin_watch_readiness.py tests/test_evm_policy_load.py tests/test_evm_bnb_profile.py tests/test_daily_market_readiness.py tests/test_consumer_native_contract.py tests/test_native_htlc_claim_policy.py tests/test_generate_embedded.py -q
```

28 passed after the compiler headers were installed. The two C++ helper compiles (`test_consumer_contract_matches_native_p2mr_builder`, `test_native_htlc_claim_window`) now succeed. Before that install they failed with:

```
fatal error: 'cstdint' file not found
```

from `/usr/bin/c++` selecting missing GCC 14 C++ headers.
