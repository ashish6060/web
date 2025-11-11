#include "../include/Wallet.h"
#include "../include/CryptoUtils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

Wallet::Wallet() : balance(0.0) {
    generateKeys();
}

void Wallet::generateKeys() {
    // Generate private key (64 hex characters = 256 bits)
    privateKey = CryptoUtils::generateRandomHex(64);
    
    // Generate public key from private key (simplified - in reality would use elliptic curve)
    publicKey = CryptoUtils::sha256(privateKey);
    
    // Generate address from public key
    address = CryptoUtils::sha256(publicKey).substr(0, 40);
}

void Wallet::updateBalance(double amount) {
    balance += amount;
}

Transaction Wallet::createTransaction(const std::string& receiverAddress, double amount) {
    if (amount > balance) {
        throw std::runtime_error("Insufficient balance");
    }
    
    Transaction tx(address, receiverAddress, amount);
    tx.signTransaction(privateKey);
    
    return tx;
}

void Wallet::addTransactionToHistory(const Transaction& tx) {
    transactionHistory.push_back(tx);
}

void Wallet::display() const {
    std::cout << "\n========== WALLET INFORMATION ==========" << std::endl;
    std::cout << "Address: " << address << std::endl;
    std::cout << "Public Key: " << publicKey.substr(0, 16) << "..." << std::endl;
    std::cout << "Private Key: " << privateKey.substr(0, 16) << "... (Keep Secret!)" << std::endl;
    std::cout << "Balance: " << std::fixed << std::setprecision(8) << balance << " coins" << std::endl;
    std::cout << "========================================\n" << std::endl;
}

void Wallet::displayTransactionHistory() const {
    std::cout << "\n========== TRANSACTION HISTORY ==========" << std::endl;
    if (transactionHistory.empty()) {
        std::cout << "No transactions yet." << std::endl;
    } else {
        for (size_t i = 0; i < transactionHistory.size(); i++) {
            std::cout << "\n--- Transaction " << (i + 1) << " ---" << std::endl;
            transactionHistory[i].display();
        }
    }
    std::cout << "=========================================\n" << std::endl;
}

bool Wallet::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << "ADDRESS:" << address << std::endl;
    file << "PUBLIC_KEY:" << publicKey << std::endl;
    file << "PRIVATE_KEY:" << privateKey << std::endl;
    file << "BALANCE:" << std::fixed << std::setprecision(8) << balance << std::endl;
    
    file.close();
    return true;
}

bool Wallet::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 1);
            
            if (key == "ADDRESS") {
                address = value;
            } else if (key == "PUBLIC_KEY") {
                publicKey = value;
            } else if (key == "PRIVATE_KEY") {
                privateKey = value;
            } else if (key == "BALANCE") {
                balance = std::stod(value);
            }
        }
    }
    
    file.close();
    return true;
}
