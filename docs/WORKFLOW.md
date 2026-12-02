# AI MAN — Workflow

Repo: **Snjackson025/AI-MAN-repo** (branch `main`, plus `dev`).

## The program

`AIMAN.cpp` — OMNI MAN™ v5.2, a hardened risk + cryptographic
integrity system in a single C++17 file:

- **CryptoVault**: SHA-256 hashing and AES-256-GCM encryption
  through OpenSSL.
- **RiskEngine**: trade validation with per-asset-class exposure
  limits (Equity 25%, Crypto 15%, Commodity 20%, FX 10%), a 2x
  leverage cap, and division-by-zero guards; plus a statistical
  risk report (mean, variance, standard deviation, Sharpe ratio,
  95% VaR, beta, max drawdown).
- **AuditLedger**: a blockchain-style, SHA-256 hash-chained,
  thread-safe audit ledger with integrity verification.
- **OmniManSystem**: ties it together behind 8 security guards.
- **`main()`** runs four trade tests (one valid, three rejected by
  the guards), a 30-day risk analysis, an integrity check, a full
  ledger display, and a clean shutdown — 12 ledger entries.

The program needs **OpenSSL**. The build uses CMake and vcpkg to
provide it on Windows (see below); locally, link with `-lcrypto`.

## What the workflow does

`.github/workflows/aiman.yml` (created by Saul via the web UI):

1. Checks out the repo on `windows-latest`.
2. Installs OpenSSL with vcpkg (`openssl:x64-windows`) and
   configures the CMake build with the vcpkg toolchain file.
3. Builds with CMake (Debug). No `|| echo` — a build failure
   fails the run.
4. Runs the exe and checks the output (plain-text matches only,
   so the box-drawing characters and check marks in the output
   cannot break the checks on the Windows console):
   the system comes online, the valid trade passes at 15%
   exposure, the 30% trade exceeds the 25% equity limit, Guard 3
   fires on the zero-portfolio trade, the 20% trade exceeds the
   15% crypto limit, the chain verifies, and shutdown reports
   12 ledger entries.
5. Runs on every push/PR to `main` and daily at **06:00 UTC**.

## Vault — the AI MAN character

Run the program with the `chat` argument (`./aiman chat`, or
`chat` in the CMake run) to talk to Vault, the conversational
character inside `AIMAN.cpp` (class `VaultCharacter`). It holds a
typed conversation, remembers the user across runs in
`aiman_character_memory.txt` (name and facts — `my name is ...`,
`remember ...`, `what do you remember`, `forget ...`, `forget
all`), answers from bundled knowledge about OMNI MAN, the eight
guards, the risk limits, the ledger, and Saul's other projects,
holds opinions with reasons (it disagrees that leverage is free
money, that crypto is safe, and that risk does not matter),
answers the real local time, and never guesses — anything it does
not know gets exactly "I do not know that yet. I will not guess."

Real actions from chat, on the live system:

- `validate <portfolio> <amount> [class]` — runs a real trade
  validation through the RiskEngine (and records it in the
  ledger, exactly as the default run does).
- `risk report` — runs the real statistical risk report on the
  30-day sample series (mean, variance, Sharpe, VaR, beta, max
  drawdown).
- `verify` — verifies the whole hash chain for tampering.
- `ledger` — displays the live ledger; `ledger size` counts it.
- `hash <text>` — hashes with real SHA-256.

Honest limits, stated in chat: no microphone, camera, or speaker,
and no network, so no live market data, news, or weather — FoxMail
and Call_VarsAI14 are the projects with live data. Vault gives
risk opinions, never financial advice: a validation is a risk
check, not a recommendation. Say `bye` to close the vault; the
shutdown record is written to the ledger.

## Local check

```bash
bash scripts/aiman-check.sh
```

Compiles with `g++ -std=c++17 -Wall -Wextra -lcrypto` and runs
the same checks the workflow runs. Must print `ALL CHECKS PASSED`.
It then runs two scripted `chat` sessions with Vault — the first
remembers a name and a fact, the second recalls them (proving
memory across runs), checks the real local time, runs a real
passing and a real rejected trade validation, a real risk report,
a real chain verification, counts the ledger (7 entries before
shutdown, 8 after, genesis block included), hashes "hello" with
real SHA-256, asks an opinion question and an unknowable question,
then forgets the fact. 14 character checks in all.

## History

- 2026-11-27: Saul pasted OMNI MAN v5.2 for the AI MAN project
  (the last tracker project; no repo existed for it). Verified
  read-only in /tmp: compiles clean zero warnings, run exit 0,
  all four trade tests fire as designed, chain VALID, 12 ledger
  entries. Two approved fixes, neither changing behavior:
  `#define _CRT_SECURE_NO_WARNINGS` at the top (MSVC refuses
  `localtime` without it) and `#include <cstdint>` (the code
  uses `uint8_t` without including it). Output verified
  identical before and after the fixes.
