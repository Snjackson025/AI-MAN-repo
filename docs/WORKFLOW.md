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

## Local check

```bash
bash scripts/aiman-check.sh
```

Compiles with `g++ -std=c++17 -Wall -Wextra -lcrypto` and runs
the same checks the workflow runs. Must print `ALL CHECKS PASSED`.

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
