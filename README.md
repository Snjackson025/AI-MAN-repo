# AI MAN

A multi-agent system for anything. Vault leads a team of agents
that work together on any task — trading, crypto, research, and
memory — inside OMNI MAN v5.2, a hardened risk and cryptographic
integrity system.

## The team

- **Vault** (lead) — guards the vault and runs the team. He
  talks, remembers, holds opinions, and acts on the system's
  real features.
- **Trader** — markets. Validates trades through the real
  RiskEngine and runs real statistical risk reports.
- **Keeper** — crypto. Hashes with real SHA-256 and verifies and
  displays the hash-chained audit ledger.
- **Scout** — research. Answers general questions from bundled
  knowledge and says plainly what it does not know.
- **Scribe** — memory. Keeps names and facts in
  `aiman_character_memory.txt`, so the team remembers them
  across runs.

Every agent uses the exact no-guess fallback: "I do not know that
yet. I will not guess."

## What the system does

- **RiskEngine**: trade validation with per-asset-class exposure
  limits (Equity 25%, Crypto 15%, Commodity 20%, FX 10%), a 2x
  leverage cap, and a 5% daily VaR limit; plus a statistical risk
  report (mean, variance, standard deviation, Sharpe ratio, 95%
  VaR, beta, max drawdown) on a 30-day sample series.
- **AuditLedger**: a blockchain-style, SHA-256 hash-chained,
  thread-safe audit ledger starting from the
  `OMNI_MAN_v5.2_GENESIS` block, with integrity verification.
- **CryptoVault**: SHA-256 hashing and AES-256-GCM encryption
  through OpenSSL. There is no wallet and no balances in this
  build — the vault holds hashes and encrypted records, not
  money.
- **Eight security guards**: math operations, square-root
  zero-check, division-by-zero protection, SHA-256 hashing,
  AES-256-GCM encryption, mutex-protected ledger, atomic
  operational flags, input sanitization.

## Commands

Talk to the team with `./AIMAN chat` (or `--chat`):

```
agents              List the team and their roles
ask <agent> <msg>   Talk to one agent by name
delegate <task>     Vault hands the task to the right agent
team <task>         The crew works on it together, Vault summarizes
handoffs            Show the handoff log
```

Vault also answers directly: `validate <portfolio> <amount>
[class]`, `risk report`, `verify`, `ledger`, `ledger size`,
`hash <text>`, `remember ...`, `what do you remember`,
`forget ...`, the local time, and bundled knowledge and opinions.
Free chat is routed by keyword — trade/risk to Trader,
hash/ledger/verify/crypto to Keeper, remember/recall to Scribe,
general questions to Scout — and anything else to Vault. Say
`bye` to close the vault.

On a plain run (no arguments) the program runs its demo: four
trade tests, a 30-day risk analysis, an integrity check, a full
ledger display, and a clean shutdown — 12 ledger entries.

## Build and run

Requires CMake 3.20+, a C++17 compiler, and OpenSSL.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/AIMAN
```

On Windows the workflow installs OpenSSL with vcpkg. Locally on
Linux, link with `-lcrypto` (see `scripts/aiman-check.sh`).

## Honest boundary

There is no network access and no live market data, news, or
weather — returns are a built-in 30-day sample series and the
ledger is demo data. Vault gives risk opinions, never financial
advice: a validation is a risk check, not a recommendation.
Names and facts persist in `aiman_character_memory.txt`;
everything else is session-only.

## Status

- Multi-agent v2.0 on OMNI MAN v5.2 (Vault, Trader, Keeper, Scout, Scribe)
- Workflows: AI MAN, Android APK, Attach APK to v3.5 (daily 06:00 UTC)
- Branches: main (default), dev
- Android app: v3.5 release on GitHub
