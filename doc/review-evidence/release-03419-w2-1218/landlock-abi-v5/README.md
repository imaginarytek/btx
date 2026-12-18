# Evidence: computenet Landlock ABI v6 scoped guard for Linux 6.10-6.11

- Base: `btxchain/btx@release-0.34.19` (`fb25dc4d099110597ed7858f932133e79703c006`)
- Fix commit: `7c82d08335a0aad887f108b77b448ff6bbbd9a08`
- Environment: Linux x86_64, OpenSSL 3.5.0, GCC C++20
- `before.log`: stock `src/computenet/worker/sandbox.cpp` fails to compile against Linux 6.10-6.11 Landlock ABI v5 headers (`error: 'struct landlock_ruleset_attr' has no member named 'scoped'`)
- `after.log`: candidate `src/computenet/worker/sandbox.cpp` compiles cleanly with `-Wall -Wextra` under both Linux 6.10-6.11 ABI v5 headers and real host headers
- `controls.log`: full standalone ComputeNet CTest passes 12/12
