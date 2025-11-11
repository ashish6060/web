#include "../include/Blockchain.h"
#include "../include/CryptoUtils.h"
#include <iostream>
#include <sstream>
#include <iomanip>

// Block Implementation
Block::Block(int idx, const std::vector<Transaction>& txs, const std::string& prevHash)
    : index(idx), transactions(txs), previousHash(prevHash), nonce(0) {
    timestamp = time(nullptr);
    hash = calculateHash();
}

std::string Block::calculateHash() const {
    std::stringstream ss;
    ss << index << timestamp << previousHash << nonce;
    
    // Include all transactions in hash
    for (const auto& tx : transactions) {
        ss << tx.serialize();
    }
    
    return CryptoUtils::sha256(ss.str());
}

void Block::mineBlock(int difficulty) {
    std::string target(difficulty, '0');
    
    std::cout << "Mining block " << index << "..." << std::endl;
    
    while (hash.substr(0, difficulty) != target) {
        nonce++;
        hash = calculateHash();
    }
    
    std::cout << "Block mined! Hash: " << hash << std::endl;
    std::cout << "Nonce: " << nonce << std::endl;
}

void Block::display() const {
    std::cout << "\n========== BLOCK " << index << " ==========" << std::endl;
    std::cout << "Hash: " << hash << std::endl;
    std::cout << "Previous Hash: " << previousHash << std::endl;
    std::cout << "Nonce: " << nonce << std::endl;
    
    char timeStr[100];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", timeinfo);
    std::cout << "Timestamp: " << timeStr << std::endl;
    
    std::cout << "Transactions (" << transactions.size() << "):" << std::endl;
    for (size_t i = 0; i < transactions.size(); i++) {
        std::cout << "\n  Transaction " << (i + 1) << ":" << std::endl;
        std::cout << "  From: " << transactions[i].getSender() << std::endl;
        std::cout << "  To: " << transactions[i].getReceiver() << std::endl;
        std::cout << "  Amount: " << std::fixed << std::setprecision(8) 
                  << transactions[i].getAmount() << std::endl;
    }
    std::cout << "====================================\n" << std::endl;
}

// Blockchain Implementation
Blockchain::Blockchain(int diff, double reward) 
    : difficulty(diff), miningReward(reward) {
    chain.push_back(createGenesisBlock());
}

Block Blockchain::createGenesisBlock() {
    std::vector<Transaction> genesisTransactions;
    Transaction genesisTx("GENESIS", "GENESIS", 0.0);
    genesisTransactions.push_back(genesisTx);
    
    Block genesis(0, genesisTransactions, "0");
    return genesis;
}

Block Blockchain::getLatestBlock() const {
    return chain.back();
}

void Blockchain::addTransaction(const Transaction& tx) {
    // Validate transaction
    if (tx.getSender() == "SYSTEM" || tx.getSignature().empty()) {
        // System transactions (mining rewards) don't need validation
        if (tx.getSender() != "SYSTEM") {
            std::cout << "Transaction must be signed!" << std::endl;
            return;
        }
    }
    
    pendingTransactions.push_back(tx);
    std::cout << "Transaction added to pending pool." << std::endl;
}

void Blockchain::minePendingTransactions(const std::string& minerAddress) {
    if (pendingTransactions.empty()) {
        std::cout << "No pending transactions to mine." << std::endl;
        return;
    }
    
    // Create mining reward transaction
    Transaction rewardTx("SYSTEM", minerAddress, miningReward);
    pendingTransactions.push_back(rewardTx);
    
    // Create new block with pending transactions
    Block newBlock(chain.size(), pendingTransactions, getLatestBlock().getHash());
    newBlock.mineBlock(difficulty);
    
    chain.push_back(newBlock);
    
    // Clear pending transactions
    pendingTransactions.clear();
    
    std::cout << "Block successfully mined and added to blockchain!" << std::endl;
}

double Blockchain::getBalance(const std::string& address) const {
    double balance = 0.0;
    
    for (const auto& block : chain) {
        for (const auto& tx : block.getTransactions()) {
            if (tx.getSender() == address) {
                balance -= tx.getAmount();
            }
            if (tx.getReceiver() == address) {
                balance += tx.getAmount();
            }
        }
    }
    
    return balance;
}

bool Blockchain::isChainValid() const {
    for (size_t i = 1; i < chain.size(); i++) {
        const Block& currentBlock = chain[i];
        const Block& previousBlock = chain[i - 1];
        
        // Check if current block hash is valid
        if (currentBlock.getHash() != currentBlock.calculateHash()) {
            std::cout << "Block " << i << " has invalid hash!" << std::endl;
            return false;
        }
        
        // Check if previous hash matches
        if (currentBlock.getPreviousHash() != previousBlock.getHash()) {
            std::cout << "Block " << i << " has invalid previous hash!" << std::endl;
            return false;
        }
        
        // Check proof of work
        std::string target(difficulty, '0');
        if (currentBlock.getHash().substr(0, difficulty) != target) {
            std::cout << "Block " << i << " doesn't meet proof of work requirement!" << std::endl;
            return false;
        }
    }
    
    return true;
}

void Blockchain::display() const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "       BLOCKCHAIN INFORMATION" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Chain Length: " << chain.size() << " blocks" << std::endl;
    std::cout << "Difficulty: " << difficulty << std::endl;
    std::cout << "Mining Reward: " << miningReward << " coins" << std::endl;
    std::cout << "Pending Transactions: " << pendingTransactions.size() << std::endl;
    std::cout << "Chain Valid: " << (isChainValid() ? "Yes" : "No") << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    for (const auto& block : chain) {
        block.display();
    }
}

std::vector<Transaction> Blockchain::getTransactionHistory(const std::string& address) const {
    std::vector<Transaction> history;
    
    for (const auto& block : chain) {
        for (const auto& tx : block.getTransactions()) {
            if (tx.getSender() == address || tx.getReceiver() == address) {
                history.push_back(tx);
            }
        }
    }
    
    return history;
}
