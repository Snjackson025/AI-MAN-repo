# AI MAN

Your personal AI manager. Vault (the keeper) handles trades, risk, crypto and memory.

## What it does

- **Vault, the character:** a conversational AI manager in the terminal. He remembers what you tell him during the session, holds opinions, and reacts — ask him about crypto, stocks, or AI, ask him to analyze a trade, or just chat. He will not guess about things he does not know.
- **Trading system (OmniManSystem):** 8 symbols with a built-in price snapshot (AAPL, GOOGL, MSFT, TSLA, NVDA, AMZN, META, NFLX). Validates trades (symbol, BUY/SELL, quantity, price) and records them.
- **Risk reports:** mean return, variance, standard deviation, Sharpe ratio, Value at Risk (95%), beta, and max drawdown for a symbol.
- **CryptoVault:** a crypto wallet (BTC, ETH, SOL, USDT) with a transaction ledger. Every entry is hashed with a from-scratch SHA-256 implementation, and the ledger's integrity can be verified.
- **SHA-256:** a full implementation written from scratch, also available from the command line (`hash <text>`).

## Commands

```
talk <message>   Chat with Vault (he remembers)
help             Show this help
stats            Show Vault's memory & risk stats
market           Show market snapshot & risk reports
trade            Validate a sample trade
wallet           Show crypto wallet summary
hash <text>      SHA-256 hash of text
exit             Quit
```

Inside the chat loop you can also type `trade`, `risk`, `wallet`, `opinion`, `who are you`, `joke`, `reset`, or just talk.

On startup Vault runs a short demo — four validated trades, risk reports for AAPL and NVDA, and a ledger check — then opens the chat loop.

## Build and run

Requires CMake 3.10+, a C++17 compiler, and PortAudio for the voice agent.

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/AIMAN
```

## Honest boundary

There is no network access and no live market data. Prices and returns are built-in snapshots, and the wallet and ledger are demo data. Vault's memory lasts for the session.

## Status

- Vault version 1.0
- Workflows: AI MAN, Android APK, Attach APK to v3.5 (daily 06:00 UTC)
- Branches: main (default), dev
- Android app: v3.5 release on GitHub
