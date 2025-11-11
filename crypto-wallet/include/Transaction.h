#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

class Transaction {
private:
    std::string txId;
    std::string sender;
    std::string receiver;
    double amount;
    time_t timestamp;
    std::string signature;
    
public:
    Transaction(const std::string& from, const std::string& to, double amt);
    
    // Getters
    std::string getTxId() const { return txId; }
    std::string getSender() const { return sender; }
    std::string getReceiver() const { return receiver; }
    double getAmount() const { return amount; }
    time_t getTimestamp() const { return timestamp; }
    std::string getSignature() const { return signature; }
    
    // Generate transaction ID
    void generateTxId();
    
    // Sign transaction with private key
    void signTransaction(const std::string& privateKey);
    
    // Verify transaction signature
    bool verifyTransaction(const std::string& publicKey) const;
    
    // Get transaction data for hashing
    std::string getTransactionData() const;
    
    // Display transaction details
    void display() const;
    
    // Serialize transaction to string
    std::string serialize() const;
};

#endif // TRANSACTION_H
