#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <vector>
#include <string>
#include <ctime>
#include "Transaction.h"

class Block {
private:
    int index;
    time_t timestamp;
    std::vector<Transaction> transactions;
    std::string previousHash;
    std::string hash;
    int nonce;
    
public:
    Block(int idx, const std::vector<Transaction>& txs, const std::string& prevHash);
    
    // Getters
    int getIndex() const { return index; }
    time_t getTimestamp() const { return timestamp; }
    std::vector<Transaction> getTransactions() const { return transactions; }
    std::string getPreviousHash() const { return previousHash; }
    std::string getHash() const { return hash; }
    int getNonce() const { return nonce; }
    
    // Calculate block hash
    std::string calculateHash() const;
    
    // Mine block with proof-of-work
    void mineBlock(int difficulty);
    
    // Display block information
    void display() const;
};

class Blockchain {
private:
    std::vector<Block> chain;
    int difficulty;
    std::vector<Transaction> pendingTransactions;
    double miningReward;
    
public:
    Blockchain(int diff = 2, double reward = 50.0);
    
    // Get the latest block
    Block getLatestBlock() const;
    
    // Add transaction to pending pool
    void addTransaction(const Transaction& tx);
    
    // Mine pending transactions
    void minePendingTransactions(const std::string& minerAddress);
    
    // Get balance of an address
    double getBalance(const std::string& address) const;
    
    // Validate the blockchain
    bool isChainValid() const;
    
    // Display the entire blockchain
    void display() const;
    
    // Get transaction history for an address
    std::vector<Transaction> getTransactionHistory(const std::string& address) const;
    
    // Get pending transactions
    std::vector<Transaction> getPendingTransactions() const { return pendingTransactions; }
    
private:
    // Create genesis block
    Block createGenesisBlock();
};

#endif // BLOCKCHAIN_H
