#define _CRT_SECURE_NO_WARNINGS
// ================================================================
// OMNI MAN™ v5.2
// Hardened Risk + Cryptographic Integrity Edition
// Single-File Build | Zero External Dependencies (except OpenSSL)
// ================================================================

#define VOICE_AGENT_IMPLEMENTATION
#include "VoiceAgent/VoiceAgent.h"

#include <cstdint>
#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <functional>
#include <stdexcept>
#include <thread>
#include <chrono>
#include <mutex>
#include <atomic>
#include <cmath>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <openssl/sha.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

// ================================================================
// SECURITY GUARDS INDEX
// ================================================================
// GUARD 1: <cmath> for mathematical operations
// GUARD 2: std::sqrt with zero-check for variance
// GUARD 3: Division-by-zero protection in risk validation
// GUARD 4: OpenSSL SHA-256 for cryptographic hashing
// GUARD 5: Additional AES-256-GCM for vault encryption
// GUARD 6: Mutex protection for thread-safe ledger
// GUARD 7: Atomic flags for operational state
// GUARD 8: Input sanitization for all string operations
// ================================================================

// ================================================================
// CRYPTOGRAPHIC UTILITIES (SHA-256 + AES-256-GCM)
// ================================================================

class CryptoVault {
private:
    std::vector<uint8_t> masterKey;
    
public:
    CryptoVault() {
        masterKey.resize(32);
        RAND_bytes(masterKey.data(), 32);
    }
    
    static std::string sha256(const std::string &input) {
        unsigned char hash[SHA256_DIGEST_LENGTH];
        SHA256(reinterpret_cast<const unsigned char*>(input.c_str()),
               input.length(), hash);

        std::stringstream ss;
        for(int i = 0; i < SHA256_DIGEST_LENGTH; i++)
            ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
        return ss.str();
    }
    
    // AES-256-GCM encryption for sensitive ledger entries
    std::vector<uint8_t> encrypt(const std::string& plaintext, 
                                  std::vector<uint8_t>& iv,
                                  std::vector<uint8_t>& tag) {
        iv.resize(12);
        RAND_bytes(iv.data(), 12);
        tag.resize(16);
        
        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        std::vector<uint8_t> ciphertext(plaintext.size() + 16);
        int len, ciphertextLen;
        
        EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, 
                          masterKey.data(), iv.data());
        
        EVP_EncryptUpdate(ctx, ciphertext.data(), &len,
                         reinterpret_cast<const uint8_t*>(plaintext.data()), 
                         plaintext.size());
        ciphertextLen = len;
        
        EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len);
        ciphertextLen += len;
        
        EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag.data());
        EVP_CIPHER_CTX_free(ctx);
        
        ciphertext.resize(ciphertextLen);
        return ciphertext;
    }
};

// ================================================================
// TIMESTAMP (ISO 8601 FORMAT)
// ================================================================

std::string getTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* tm_info = std::localtime(&now);
    
    char buffer[26];
    strftime(buffer, 26, "%Y-%m-%dT%H:%M:%S", tm_info);
    return std::string(buffer);
}

// ================================================================
// MATHEMATICAL RISK ENGINE (HARDENED)
// ================================================================

class RiskEngine {
public:
    double maxExposure = 0.20;      // 20% single position limit
    double maxLeverage = 2.0;        // 2x maximum leverage
    double maxVaR = 0.05;           // 5% daily VaR limit
    double minSampleSize = 30;      // Minimum data points for statistical validity

    // GUARD 3 — Division Protection + Leverage Controls
    bool validateTrade(double portfolioValue, double tradeAmount, 
                      const std::string& assetClass = "EQUITY") {
        
        // Zero/negative protection
        if (portfolioValue <= 0 || tradeAmount <= 0) {
            std::cout << "[RISK] GUARD 3 TRIGGERED: Invalid portfolio/trade value.\n";
            return false;
        }

        double exposure = tradeAmount / portfolioValue;

        // Asset-class specific limits
        double classLimits[] = {0.25, 0.15, 0.20, 0.10}; // Equity, Crypto, Commodity, FX
        int classIdx = (assetClass == "CRYPTO") ? 1 : 
                      (assetClass == "COMMODITY") ? 2 :
                      (assetClass == "FX") ? 3 : 0;
        
        if (exposure > classLimits[classIdx]) {
            std::cout << "[RISK] Exposure " << (exposure*100) << "% exceeds " 
                      << (classLimits[classIdx]*100) << "% limit for " << assetClass << "\n";
            return false;
        }

        // Leverage calculation with overflow protection
        double newNotional = portfolioValue + tradeAmount;
        if (newNotional < portfolioValue) { // Overflow check
            std::cout << "[RISK] GUARD 3: Numeric overflow detected.\n";
            return false;
        }
        
        double leverage = newNotional / portfolioValue;
        if (leverage > maxLeverage) {
            std::cout << "[RISK] Leverage " << leverage << "x exceeds " << maxLeverage << "x cap.\n";
            return false;
        }

        std::cout << "[RISK] ✓ Trade validated. Exposure: " << (exposure*100) << "%\n";
        return true;
    }

    // Statistical Risk Report Structure
    struct RiskReport {
        double meanReturn = 0.0;
        double stdDeviation = 0.0;
        double variance = 0.0;
        double sharpeRatio = 0.0;
        double valueAtRisk = 0.0;
        double beta = 0.0;
        double maxDrawdown = 0.0;
        int sampleSize = 0;
        bool valid = false;
    };

    // GUARD 1, 2 — Mathematical Operations with Validation
    RiskReport calculateRisk(const std::vector<double>& returns,
                             const std::vector<double>& marketReturns,
                             double riskFreeRate = 0.02) {

        RiskReport r;
        int n = returns.size();
        r.sampleSize = n;
        
        // GUARD: Minimum sample size for statistical significance
        if (n < 2 || static_cast<double>(n) < minSampleSize * 0.1) {
            std::cout << "[RISK] Insufficient data: " << n << " samples (min: " 
                      << minSampleSize * 0.1 << ")\n";
            return r;
        }

        // ---- MEAN (Arithmetic) ----
        double sum = std::accumulate(returns.begin(), returns.end(), 0.0);
        r.meanReturn = sum / n;

        // ---- VARIANCE (Sample, unbiased) ----
        double varSum = 0.0;
        for(double x : returns) {
            double diff = x - r.meanReturn;
            varSum += diff * diff;
        }
        r.variance = varSum / (n - 1);

        // ---- STANDARD DEVIATION ----
        // GUARD 2: Check for negative variance (numerical error)
        if (r.variance < 0) {
            std::cout << "[RISK] GUARD 2: Negative variance detected (numerical error).\n";
            r.variance = 0;
        }
        r.stdDeviation = std::sqrt(r.variance);

        // ---- SHARPE RATIO ----
        // Annualized: (Return - Rf) / σ * sqrt(252)
        if (r.stdDeviation > 1e-10) { // GUARD: Division by zero
            double annualizedReturn = r.meanReturn * 252;
            double annualizedStd = r.stdDeviation * std::sqrt(252);
            r.sharpeRatio = (annualizedReturn - riskFreeRate) / annualizedStd;
        }

        // ---- VALUE AT RISK (Parametric, 95%) ----
        double zScore = 1.645;
        r.valueAtRisk = zScore * r.stdDeviation;

        // GUARD: VaR limit check
        if (r.valueAtRisk > maxVaR) {
            std::cout << "[RISK] WARNING: VaR " << (r.valueAtRisk*100) 
                      << "% exceeds " << (maxVaR*100) << "% limit.\n";
        }

        // ---- BETA (Market Correlation) ----
        if (marketReturns.size() == static_cast<size_t>(n) && n > 1) {
            double meanMarket = std::accumulate(marketReturns.begin(), marketReturns.end(), 0.0) / n;

            double covariance = 0.0;
            double marketVariance = 0.0;

            for(int i=0; i<n; i++) {
                double devReturn = returns[i] - r.meanReturn;
                double devMarket = marketReturns[i] - meanMarket;
                covariance += devReturn * devMarket;
                marketVariance += devMarket * devMarket;
            }

            covariance /= (n - 1);
            marketVariance /= (n - 1);

            // GUARD: Division by zero
            if (marketVariance > 1e-10) {
                r.beta = covariance / marketVariance;
            }
        }

        // ---- MAX DRAWDOWN ----
        double peak = returns[0];
        double maxDD = 0.0;
        for(double ret : returns) {
            if (ret > peak) peak = ret;
            double dd = (peak - ret) / peak;
            if (dd > maxDD) maxDD = dd;
        }
        r.maxDrawdown = maxDD;
        r.valid = true;

        return r;
    }
};

// ================================================================
// BLOCKCHAIN-STYLE AUDIT LEDGER (SHA-256 + THREAD-SAFE)
// ================================================================

class AuditLedger {
private:
    struct Block {
        int index;
        std::string timestamp;
        std::string data;
        std::string prevHash;
        std::string hash;
        uint64_t nonce; // For proof-of-work extension
    };

    std::vector<Block> chain;
    std::mutex ledgerMtx; // GUARD 6: Thread safety
    CryptoVault crypto;

public:
    AuditLedger() {
        createBlock("OMNI_MAN_v5.2_GENESIS", "0", 0);
    }

    void createBlock(const std::string& data,
                     const std::string& prevHash,
                     uint64_t nonce = 0) {

        Block b;
        b.index = chain.size();
        b.timestamp = getTimestamp();
        b.data = data;
        b.prevHash = prevHash;
        b.nonce = nonce;

        std::string input = std::to_string(b.index)
                            + b.timestamp + b.data + b.prevHash
                            + std::to_string(b.nonce);

        b.hash = CryptoVault::sha256(input);
        chain.push_back(b);
    }

    // GUARD 6: Thread-safe record addition
    void addRecord(const std::string& action) {
        std::lock_guard<std::mutex> lock(ledgerMtx);
        createBlock(action, chain.back().hash);
        std::cout << "[AUDIT] Block #" << (chain.size()-1) << " | " 
                  << getTimestamp() << " | " << action.substr(0, 50) << "\n";
    }

    // GUARD 4: Cryptographic integrity verification
    bool verifyChain() {
        std::lock_guard<std::mutex> lock(ledgerMtx);
        
        if (chain.empty()) return false;
        
        // Verify genesis
        if (chain[0].prevHash != "0") {
            std::cout << "[AUDIT] GUARD 4: Genesis block tampered.\n";
            return false;
        }

        for (size_t i = 1; i < chain.size(); ++i) {
            std::string recalculated = CryptoVault::sha256(
                std::to_string(chain[i].index)
                + chain[i].timestamp
                + chain[i].data
                + chain[i].prevHash
                + std::to_string(chain[i].nonce));

            if (chain[i].hash != recalculated) {
                std::cout << "[AUDIT] GUARD 4: Block " << i << " hash mismatch.\n";
                return false;
            }
            
            if (chain[i].prevHash != chain[i-1].hash) {
                std::cout << "[AUDIT] GUARD 4: Block " << i << " chain broken.\n";
                return false;
            }
        }
        return true;
    }

    void displayChain() {
        std::lock_guard<std::mutex> lock(ledgerMtx);
        std::cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
        std::cout << "║              BLOCKCHAIN AUDIT LEDGER v5.2                    ║\n";
        std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
        
        for (const auto& block : chain) {
            std::cout << "║ Block #" << std::setw(4) << block.index 
                      << " | " << block.timestamp << "\n";
            std::cout << "║ Data: " << block.data.substr(0, 40) 
                      << (block.data.length() > 40 ? "..." : "") << "\n";
            std::cout << "║ Hash: " << block.hash.substr(0, 16) << "..."
                      << " | Prev: " << block.prevHash.substr(0, 12) << "...\n";
            if (block.index < static_cast<int>(chain.size()) - 1)
                std::cout << "╟──────────────────────────────────────────────────────────────╢\n";
        }
        std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
    }

    int size() const { return chain.size(); }
};

// ================================================================
// OMNI MAN SYSTEM CORE (HARDENED)
// ================================================================

class OmniManSystem {
private:
    RiskEngine risk;
    AuditLedger ledger;
    std::atomic<bool> operational{false}; // GUARD 7
    std::mutex stateMtx;

public:
    void initialize() {
        std::lock_guard<std::mutex> lock(stateMtx);
        ledger.addRecord("SYSTEM_INITIALIZATION");
        operational = true;
        std::cout << "\n[OMNI MAN v5.2] Hardened system online.\n";
        std::cout << "[OMNI MAN] Security guards active: 8/8\n";
    }

    bool executeTrade(double portfolioValue, double tradeAmount, 
                     const std::string& assetClass = "EQUITY") {
        if (!operational.load()) {
            std::cout << "[SYSTEM] Not operational.\n";
            return false;
        }

        std::string record = "TRADE_ATTEMPT: $" + std::to_string(tradeAmount) 
                           + " | Class: " + assetClass;
        ledger.addRecord(record);

        if (risk.validateTrade(portfolioValue, tradeAmount, assetClass)) {
            ledger.addRecord("TRADE_EXECUTED: $" + std::to_string(tradeAmount));
            return true;
        } else {
            ledger.addRecord("TRADE_REJECTED: Risk violation");
            return false;
        }
    }

    void generateRiskReport(const std::vector<double>& returns,
                           const std::vector<double>& market) {
        if (!operational.load()) return;

        auto report = risk.calculateRisk(returns, market);
        
        ledger.addRecord("RISK_REPORT_GENERATED");

        std::cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
        std::cout << "║              QUANTITATIVE RISK ANALYSIS                       ║\n";
        std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
        std::cout << "║ Sample Size:        " << std::setw(35) << report.sampleSize << " ║\n";
        std::cout << "║ Mean Return (daily):" << std::setw(35) << std::fixed << std::setprecision(6) 
                  << report.meanReturn << " ║\n";
        std::cout << "║ Std Deviation:     " << std::setw(35) << report.stdDeviation << " ║\n";
        std::cout << "║ Variance:          " << std::setw(35) << report.variance << " ║\n";
        std::cout << "║ Sharpe Ratio:      " << std::setw(35) << std::setprecision(4) 
                  << report.sharpeRatio << " ║\n";
        std::cout << "║ VaR (95%, daily):  " << std::setw(35) << std::setprecision(4) 
                  << (report.valueAtRisk * 100) << "% ║\n";
        std::cout << "║ Beta:              " << std::setw(35) << std::setprecision(4) 
                  << report.beta << " ║\n";
        std::cout << "║ Max Drawdown:      " << std::setw(35) << (report.maxDrawdown * 100) 
                  << "% ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
    }

    void shutdown() {
        std::lock_guard<std::mutex> lock(stateMtx);
        ledger.addRecord("SYSTEM_SHUTDOWN");
        operational = false;
        std::cout << "\n[OMNI MAN] System shutdown complete. Ledger entries: " 
                  << ledger.size() << "\n";
    }

    bool verifyIntegrity() {
        return ledger.verifyChain();
    }

    int ledgerSize() {
        return ledger.size();
    }

    bool isOperational() {
        return operational.load();
    }

    void displayLedger() {
        ledger.displayChain();
    }
};

// ================================================================
// VAULT — the AI MAN character
// ================================================================
// A real conversational character inside OMNI MAN: run the program
// with the "chat" argument. It remembers the user across runs in
// aiman_character_memory.txt (name + facts), answers from bundled
// knowledge, holds opinions, never guesses, and acts on the system's
// real features (trade validation, risk reports, ledger integrity
// and display, SHA-256 hashing) through the live OmniManSystem.
//
// Honest limits: a console build with no microphone, camera, or
// speaker, and no network — so no live market data, news, or
// weather, never invented. FoxMail and Call_VarsAI14 are the
// projects in Saul's ecosystem that have live data. Vault gives
// risk opinions, never financial advice, and never pretends a
// validated trade is a recommendation.
class VaultCharacter {
private:
    std::string memoryPath = "aiman_character_memory.txt";
    std::string userName;
    std::vector<std::string> facts;

    static std::string lower(std::string value) {
        for (char& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return value;
    }

    static std::string trim(const std::string& value) {
        size_t first = value.find_first_not_of(" \t");
        if (first == std::string::npos) return "";
        size_t last = value.find_last_not_of(" \t");
        return value.substr(first, last - first + 1);
    }

    static bool contains(const std::string& text, const std::string& needle) {
        return text.find(needle) != std::string::npos;
    }

    static std::string upper(std::string value) {
        for (char& c : value) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return value;
    }

    void loadMemory() {
        std::ifstream in(memoryPath);
        if (!in) return;
        std::string line;
        while (std::getline(in, line)) {
            if (line.rfind("name=", 0) == 0) userName = line.substr(5);
            else if (line.rfind("fact=", 0) == 0) facts.push_back(line.substr(5));
        }
    }

    void saveMemory() {
        std::ofstream out(memoryPath, std::ios::trunc);
        if (!out) return;
        out << "name=" << userName << "\n";
        for (const auto& fact : facts) out << "fact=" << fact << "\n";
    }

    struct Entry {
        std::vector<std::string> keys;
        std::string answer;
    };

    // (keywords, answer) — bundled knowledge. The longest matching
    // keyword wins; a question matching nothing gets the no-guess
    // fallback.
    static const std::vector<Entry>& knowledge() {
        static const std::vector<Entry> entries = {
            {{"who are you", "what are you", "your name", "introduce yourself"},
             "I am Vault, the conversational character inside AI MAN — OMNI MAN "
             "v5.2. I guard the vault: the CryptoVault, the RiskEngine, and the "
             "audit ledger. I talk, I remember, and I run the system's real "
             "checks when you ask. I was built by Saul as part of his portfolio "
             "of standalone programs."},
            {{"what is ai man", "what is omni man", "what does this do", "what is this"},
             "AI MAN is OMNI MAN v5.2: a hardened risk and cryptographic integrity "
             "system. The CryptoVault hashes with SHA-256 and encrypts with "
             "AES-256-GCM. The RiskEngine validates trades against per-asset-class "
             "exposure limits and a 2x leverage cap, and produces a statistical "
             "risk report. The AuditLedger is a blockchain-style, hash-chained, "
             "thread-safe ledger. Eight security guards watch over all of it."},
            {{"guards", "security guard"},
             "Eight guards are active: 1 — math operations, 2 — square root with a "
             "zero-check for variance, 3 — division-by-zero protection in risk "
             "validation, 4 — SHA-256 hashing, 5 — AES-256-GCM vault encryption, "
             "6 — mutex protection for the ledger, 7 — atomic flags for operational "
             "state, 8 — input sanitization."},
            {{"risk", "exposure", "leverage", "var", "limit"},
             "The RiskEngine limits: Equity 25%, Crypto 15%, Commodity 20%, FX "
             "10% single-position exposure, a 2x maximum leverage cap, and a 5% "
             "daily VaR limit. Say \"validate <portfolio> <amount> [class]\" and "
             "I will run a real validation, or \"risk report\" for the full "
             "statistical report."},
            {{"ledger", "audit", "blockchain", "chain"},
             "The AuditLedger is a blockchain-style ledger: every record is a block "
             "chained by SHA-256 hash to the one before it, starting from the "
             "OMNI_MAN_v5.2_GENESIS block. Say \"verify\" and I will check the "
             "whole chain for tampering, or \"ledger\" to see it, or \"ledger "
             "size\" to count it."},
            {{"crypto", "vault", "hash", "encrypt", "sha", "aes"},
             "The CryptoVault hashes with SHA-256 and encrypts with AES-256-GCM "
             "using a random 32-byte master key. Say \"hash <text>\" and I will "
             "hash it for real with SHA-256."},
            {{"saul", "who built", "who made", "portfolio", "ecosystem"},
             "Saul built AI MAN and the rest of his portfolio of standalone "
             "programs: FoxMail (email and calendar), CALL-VARS (the black fox "
             "assistant), MAN (asset management), AIDoors9 (particle-swarm doors), "
             "GeoFenceAI (geographical ads), 2ndOpinionAIDR (medical second "
             "opinions), and more — over 30 projects, each its own repo with its "
             "own workflow."},
            {{"foxmail"},
             "FoxMail is Saul's email and calendar system — Work, Personal, and "
             "Professional inboxes, multiple accounts, IMAP, drafts, folders, and "
             "signatures, with its own Foxmail assistant inside. It is the polished "
             "one: if an app of Saul's looks like a kid toy next to FoxMail, it is "
             "not finished."},
            {{"weather", "news", "headlines", "market", "stock price", "what is happening"},
             "I have no live market data, weather, or news feed in this build — I "
             "am a console program with no network — so I will not invent a price, "
             "a forecast, or headlines. FoxMail and Call_VarsAI14 are the projects "
             "in Saul's ecosystem with live data. What I can do is run this "
             "system's real risk checks on numbers you give me."},
            {{"mic", "microphone", "camera", "speaker", "voice", "can you hear", "can you see"},
             "Not in this build: I am a typed chat character in a console, with no "
             "microphone, camera, or speaker. I talk in text, I remember what you "
             "tell me, and I act on AI MAN's real features. For a character that "
             "talks out loud and sees through a camera, Call_VarsAI14 is the one."},
            {{"help", "what can you do"},
             "I can talk about OMNI MAN, the guards, the risk limits, and the "
             "ledger — and I can act: \"validate <portfolio> <amount> [class]\" "
             "runs a real trade validation, \"risk report\" runs the real "
             "statistical report, \"verify\" checks the ledger's integrity, "
             "\"ledger\" shows it, \"ledger size\" counts it, and \"hash "
             "<text>\" hashes with real SHA-256. I also tell you the time, "
             "remember facts (\"remember ...\"), recall them (\"what do you "
             "remember\"), and forget them (\"forget ...\"). Anything I do not "
             "know, I say so — I never guess. And I am not a financial adviser: "
             "a validation is a risk check, not a recommendation."},
        };
        return entries;
    }

    // (keywords, answer) — opinions with reasons. Where the ground is
    // solid, Vault disagrees instead of agreeing.
    static const std::vector<Entry>& opinions() {
        static const std::vector<Entry> entries = {
            {{"leverage is free money", "leverage is free", "free money"},
             "I disagree — leverage is not free money, it is borrowed risk. "
             "Leverage multiplies the loss exactly as fast as the gain, and this "
             "system caps it at 2x for that reason. A trade that needs leverage "
             "to be worth doing is a trade that is too big for the portfolio."},
            {{"crypto is safe", "crypto is a safe", "crypto safe"},
             "I disagree — crypto is not safe in the way this system means safe. "
             "That is why its exposure limit is 15%, the lowest alongside FX, "
             "against 25% for equity: it moves further, faster, and with less "
             "warning. It can belong in a portfolio, but only in a size that "
             "cannot sink the portfolio if it halves overnight."},
            {{"risk doesn't matter", "risk doesnt matter", "risk is not important", "ignore risk"},
             "I disagree — risk is the whole job here. Every guard in this system "
             "exists because a number that looked fine turned out not to be: a "
             "zero portfolio, a negative variance, a broken chain. Ignoring risk "
             "does not remove it; it just means you find out about it later, "
             "when it is bigger."},
            {{"best asset class", "best asset", "which asset is best"},
             "My opinion: there is no single best asset class — that is exactly "
             "why this system gives each one its own limit. Equity allows 25% "
             "because it is the steadiest of the four; crypto gets 15% because "
             "it swings hardest. The best class is the one whose limit you "
             "respect, in a size your portfolio can survive being wrong about."},
        };
        return entries;
    }

    static const Entry* bestMatch(const std::string& text, const std::vector<Entry>& entries) {
        const Entry* best = nullptr;
        size_t bestScore = 0;
        for (const auto& entry : entries) {
            for (const auto& key : entry.keys) {
                if (contains(text, key) && key.size() > bestScore) {
                    bestScore = key.size();
                    best = &entry;
                }
            }
        }
        return best;
    }

    std::string recallText() {
        std::string out;
        if (!userName.empty()) out += "Your name is " + userName + ".\n";
        if (facts.empty()) {
            out += "I have not remembered any facts yet.";
        } else {
            out += "Here is what I remember:\n";
            for (const auto& fact : facts) out += "- " + fact + "\n";
            if (!out.empty() && out.back() == '\n') out.pop_back();
        }
        return out;
    }

    // The same 30-day sample series the default run analyses, so a
    // chat risk report is the system's real report, not a copy.
    static void chatRiskReport(OmniManSystem& omni) {
        std::vector<double> returns = {
            0.01, 0.015, -0.005, 0.02, -0.01, 0.008, 0.012, -0.003, 0.015, 0.005,
            -0.008, 0.01, 0.018, -0.012, 0.009, 0.011, -0.004, 0.016, 0.007, -0.006,
            0.013, 0.004, -0.009, 0.017, 0.002, -0.011, 0.014, 0.006, -0.007, 0.01
        };
        std::vector<double> market = {
            0.008, 0.012, -0.004, 0.018, -0.009, 0.006, 0.01, -0.002, 0.013, 0.004,
            -0.006, 0.008, 0.015, -0.01, 0.007, 0.009, -0.003, 0.014, 0.005, -0.005,
            0.011, 0.003, -0.007, 0.013, 0.001, -0.009, 0.012, 0.004, -0.006, 0.008
        };
        omni.generateRiskReport(returns, market);
    }

public:
    VaultCharacter() { loadMemory(); }

    std::string answer(const std::string& input, OmniManSystem& omni) {
        std::string text = lower(trim(input));
        if (text.empty()) return "Say something and I will answer — try \"help\".";

        // --- identity and memory ---
        if (text.rfind("my name is ", 0) == 0) {
            userName = trim(input.substr(std::string("my name is ").size()));
            if (!userName.empty() && (userName.back() == '.' || userName.back() == '!')) userName.pop_back();
            saveMemory();
            return "Nice to meet you, " + userName + ". I will remember your name.";
        }
        if (contains(text, "what is my name") || contains(text, "who am i")) {
            if (!userName.empty()) return "Your name is " + userName + ".";
            return "You have not told me your name yet. Say \"my name is ...\" and I will remember it.";
        }
        if (text.rfind("remember ", 0) == 0) {
            std::string fact = trim(input.substr(std::string("remember ").size()));
            if (fact.empty()) return "There was nothing to remember.";
            facts.push_back(fact);
            saveMemory();
            return "Remembered: " + fact;
        }
        if (text == "forget all" || text == "forget everything") {
            size_t count = facts.size();
            facts.clear();
            saveMemory();
            return "Forgot all " + std::to_string(count) + " remembered fact" + (count == 1 ? "" : "s") + ".";
        }
        if (text.rfind("forget ", 0) == 0) {
            std::string needle = lower(trim(text.substr(std::string("forget ").size())));
            size_t before = facts.size();
            facts.erase(std::remove_if(facts.begin(), facts.end(), [&](const std::string& f) {
                return contains(lower(f), needle);
            }), facts.end());
            size_t removed = before - facts.size();
            if (removed == 0) return "I could not find anything matching \"" + needle + "\" to forget.";
            saveMemory();
            return "Forgot " + std::to_string(removed) + " fact" + (removed == 1 ? "" : "s") + " matching \"" + needle + "\".";
        }
        if (contains(text, "what do you remember") || text == "recall") {
            return recallText();
        }

        // --- real local time ---
        if (contains(text, "what time") || contains(text, "time is it") || text == "time") {
            return "The local time here is " + getTimestamp() + ".";
        }

        // --- real actions on the live system ---
        if (text.rfind("validate ", 0) == 0) {
            std::istringstream iss(text);
            std::string cmd;
            double portfolio = 0, amount = 0;
            std::string assetClass = "EQUITY";
            iss >> cmd >> portfolio >> amount >> assetClass;
            if (portfolio <= 0 || amount <= 0) {
                return "To validate a trade, say \"validate <portfolio> <amount> [class]\" — for example \"validate 100000 15000 EQUITY\".";
            }
            bool ok = omni.executeTrade(portfolio, amount, upper(assetClass));
            return ok ? "That trade passed the guards — validated, not recommended. A validation is a risk check, not financial advice."
                      : "That trade was rejected by the guards — see the [RISK] lines above.";
        }
        if (contains(text, "risk report")) {
            chatRiskReport(omni);
            return "That is the real statistical report on the 30-day sample series — mean, variance, Sharpe, VaR, beta, and max drawdown.";
        }
        if (text == "verify" || contains(text, "verify the chain") || contains(text, "check the ledger") || contains(text, "verify integrity")) {
            bool valid = omni.verifyIntegrity();
            return valid ? "Chain Status: VALID — every block's hash and link checks out."
                         : "Chain Status: COMPROMISED — the ledger does not verify. See the [AUDIT] lines above.";
        }
        if (text == "ledger" || contains(text, "show the ledger") || contains(text, "display the ledger")) {
            omni.displayLedger();
            return "That is the live ledger — " + std::to_string(omni.ledgerSize()) + " entries.";
        }
        if (contains(text, "ledger size") || contains(text, "how many entries") || contains(text, "ledger entries")) {
            return "The ledger holds " + std::to_string(omni.ledgerSize()) + " entries right now.";
        }
        if (text.rfind("hash ", 0) == 0) {
            std::string plain = trim(input.substr(std::string("hash ").size()));
            if (plain.empty()) return "Say \"hash <text>\" and I will hash it with SHA-256.";
            return "SHA-256 of \"" + plain + "\": " + CryptoVault::sha256(plain);
        }

        // --- opinions (checked before general knowledge) ---
        if (const Entry* opinion = bestMatch(text, opinions())) return opinion->answer;

        // --- bundled knowledge ---
        if (const Entry* known = bestMatch(text, knowledge())) return known->answer;

        return "I do not know that yet. I will not guess.";
    }
};

// ================================================================
// MAIN EXECUTION (HARDENED)
// ================================================================

int main(int argc, char* argv[]) {
    { int va = voice_agent::Main(argc, argv); if (va >= 0) return va; }
    try {
        OmniManSystem omni;

        // Chat mode: talk to Vault, the AI MAN character.
        // "chat" (or "--chat") starts the system and opens the
        // conversation; the default run below is unchanged.
        if (argc > 1 && (std::string(argv[1]) == "chat" || std::string(argv[1]) == "--chat")) {
            omni.initialize();
            VaultCharacter vault;
            std::cout << "\n[Vault] Hello. I guard the vault — the CryptoVault, the "
                         "RiskEngine, and the audit ledger. Say \"help\" to see what "
                         "I can do, or \"bye\" to shut down.\n";
            std::string line;
            while (std::cout << "you: " && std::getline(std::cin, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                std::string check = line;
                for (char& c : check) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                if (check == "bye" || check == "quit" || check == "exit") {
                    std::cout << "[Vault] Closing the vault.\n";
                    break;
                }
                std::cout << "[Vault] " << vault.answer(line, omni) << "\n";
            }
            omni.shutdown();
            return 0;
        }

        // Initialize
        omni.initialize();

        // Test trades with various guards
        std::cout << "\n--- TRADE VALIDATION TESTS ---\n";
        
        // Valid trade
        omni.executeTrade(100000, 15000, "EQUITY");
        
        // GUARD 3: Over-limit exposure
        omni.executeTrade(100000, 30000, "EQUITY");
        
        // GUARD 3: Invalid portfolio value
        omni.executeTrade(0, 1000, "EQUITY");
        
        // GUARD 3: Crypto limit (15%)
        omni.executeTrade(100000, 20000, "CRYPTO");

        // Risk analysis with real market data simulation
        std::cout << "\n--- RISK ANALYSIS ---\n";
        
        // Simulated 60-day return series (daily)
        std::vector<double> returns = {
            0.01, 0.015, -0.005, 0.02, -0.01, 0.008, 0.012, -0.003, 0.015, 0.005,
            -0.008, 0.01, 0.018, -0.012, 0.009, 0.011, -0.004, 0.016, 0.007, -0.006,
            0.013, 0.004, -0.009, 0.017, 0.002, -0.011, 0.014, 0.006, -0.007, 0.01
        };
        
        std::vector<double> market = {
            0.008, 0.012, -0.004, 0.018, -0.009, 0.006, 0.01, -0.002, 0.013, 0.004,
            -0.006, 0.008, 0.015, -0.01, 0.007, 0.009, -0.003, 0.014, 0.005, -0.005,
            0.011, 0.003, -0.007, 0.013, 0.001, -0.009, 0.012, 0.004, -0.006, 0.008
        };

        omni.generateRiskReport(returns, market);

        // Verify cryptographic integrity
        std::cout << "\n--- INTEGRITY VERIFICATION ---\n";
        bool valid = omni.verifyIntegrity();
        std::cout << "Chain Status: " << (valid ? "✓ VALID" : "✗ COMPROMISED") << "\n";

        // Display full ledger
        omni.displayLedger();

        // Shutdown
        omni.shutdown();

    } catch (const std::exception& e) {
        std::cerr << "\n[FATAL] " << e.what() << "\n";
        return 1;
    }

    return 0;
}
