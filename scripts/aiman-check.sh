#!/bin/bash
# AI MAN local check: compile + run.
# Mirrors the GitHub workflow smoke test.
set -e
cd "$(dirname "$0")/.."
echo "== C++ compile =="
g++ -std=c++17 -Wall -Wextra -o /tmp/aiman-test AIMAN.cpp -lcrypto
echo "== C++ run =="
/tmp/aiman-test > /tmp/aiman-run.log 2>&1
echo "== C++ checks =="
grep -q "Hardened system online" /tmp/aiman-run.log
grep -q "Trade validated. Exposure: 15%" /tmp/aiman-run.log
grep -q "Exposure 30% exceeds 25% limit for EQUITY" /tmp/aiman-run.log
grep -q "GUARD 3 TRIGGERED" /tmp/aiman-run.log
grep -q "Exposure 20% exceeds 15% limit for CRYPTO" /tmp/aiman-run.log
grep -q "Chain Status:" /tmp/aiman-run.log
grep -q "System shutdown complete. Ledger entries: 12" /tmp/aiman-run.log
grep -q "Sharpe Ratio:" /tmp/aiman-run.log
echo "ALL CHECKS PASSED"
