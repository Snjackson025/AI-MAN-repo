#!/bin/bash
# AI MAN local check: compile + run.
# Mirrors the GitHub workflow smoke test.
set -e
cd "$(dirname "$0")/.."

# The Vault character writes its memory file in the working
# directory; remove it before and after so checks start clean.
rm -f aiman_character_memory.txt
trap 'rm -f aiman_character_memory.txt' EXIT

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

echo "== Vault character: run 1 remembers, run 2 recalls and acts =="
printf 'my name is Saul\nremember never risk more than I can afford to lose\nbye\n' \
  | /tmp/aiman-test chat > /tmp/aiman-character-run1.log 2>&1
grep -q "Nice to meet you, Saul" /tmp/aiman-character-run1.log
grep -q "Remembered: never risk more than I can afford to lose" /tmp/aiman-character-run1.log

# Run 2 ledger count: genesis (1) + init (1) + validate pass (2)
# + validate reject (2) + risk report (1) = 7 entries before
# shutdown (8 after).
printf 'what is my name\nwhat do you remember\nwhat time is it\nvalidate 100000 15000 EQUITY\nvalidate 100000 30000 EQUITY\nrisk report\nverify\nledger size\nhash hello\nleverage is free money\nwho won the 1998 World Cup final\nforget never risk more than I can afford to lose\nwhat do you remember\nbye\n' \
  | /tmp/aiman-test chat > /tmp/aiman-character-run2.log 2>&1
grep -q "Your name is Saul" /tmp/aiman-character-run2.log
grep -q "never risk more than I can afford to lose" /tmp/aiman-character-run2.log
grep -q "The local time here is 20" /tmp/aiman-character-run2.log
grep -q "Trade validated. Exposure: 15%" /tmp/aiman-character-run2.log
grep -q "Exposure 30% exceeds 25% limit for EQUITY" /tmp/aiman-character-run2.log
grep -q "QUANTITATIVE RISK ANALYSIS" /tmp/aiman-character-run2.log
grep -q "Chain Status: VALID" /tmp/aiman-character-run2.log
grep -q "The ledger holds 7 entries" /tmp/aiman-character-run2.log
grep -q "SHA-256 of \"hello\": 2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824" /tmp/aiman-character-run2.log
grep -q "I disagree — leverage is not free money" /tmp/aiman-character-run2.log
grep -q "I do not know that yet. I will not guess." /tmp/aiman-character-run2.log
grep -q "Forgot 1 fact" /tmp/aiman-character-run2.log
grep -q "I have not remembered any facts yet" /tmp/aiman-character-run2.log
grep -q "System shutdown complete. Ledger entries: 8" /tmp/aiman-character-run2.log
echo "VAULT CHARACTER CHECKS PASSED (14 character checks)"
