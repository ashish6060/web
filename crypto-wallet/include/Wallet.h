#ifndef WALLET_H
#define WALLET_H

#include <string>
#include <vector>
#include "Transaction.h"

class Wallet {
private:
    std::string address;
    std::string publicKey;
    std::string privateKey;
    double balance;
    std::vector<Transaction> transactionHistory;
    
public:
    Wallet();
    
    // Getters
    std::string getAddress() const { return address; }
    std::string getPublicKey() const { return publicKey; }
    std::string getPrivateKey() const { return privateKey; }
    double getBalance() const { return balance; }
    
    // Generate wallet keys and address
    void generateKeys();
    
    // Update balance
    void updateBalance(double amount);
    void setBalance(double newBalance) { balance = newBalance; }
    
    // Create a transaction
    Transaction createTransaction(const std::string& receiverAddress, double amount);
    
    // Add transaction to history
    void addTransactionToHistory(const Transaction& tx);
    
    // Display wallet information
    void display() const;
    
    // Display transaction history
    void displayTransactionHistory() const;
    
    // Save wallet to file
    bool saveToFile(const std::string& filename) const;
    
    // Load wallet from file
    bool loadFromFile(const std::string& filename);
};

#endif // WALLET_H
