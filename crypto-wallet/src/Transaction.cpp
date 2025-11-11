#include "../include/Transaction.h"
#include "../include/CryptoUtils.h"
#include <iostream>
#include <sstream>
#include <iomanip>

Transaction::Transaction(const std::string& from, const std::string& to, double amt)
    : sender(from), receiver(to), amount(amt), timestamp(time(nullptr)), signature("") {
    generateTxId();
}

void Transaction::generateTxId() {
    std::stringstream ss;
    ss << sender << receiver << amount << timestamp;
    txId = CryptoUtils::sha256(ss.str());
}

std::string Transaction::getTransactionData() const {
    std::stringstream ss;
    ss << sender << receiver << std::fixed << std::setprecision(8) << amount << timestamp;
    return ss.str();
}

void Transaction::signTransaction(const std::string& privateKey) {
    std::string data = getTransactionData();
    signature = CryptoUtils::signData(data, privateKey);
}

bool Transaction::verifyTransaction(const std::string& publicKey) const {
    if (signature.empty()) {
        return false;
    }
    std::string data = getTransactionData();
    return CryptoUtils::verifySignature(data, signature, publicKey);
}

void Transaction::display() const {
    std::cout << "Transaction ID: " << txId << std::endl;
    std::cout << "From: " << sender << std::endl;
    std::cout << "To: " << receiver << std::endl;
    std::cout << "Amount: " << std::fixed << std::setprecision(8) << amount << std::endl;
    
    // Format timestamp
    char timeStr[100];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", timeinfo);
    std::cout << "Timestamp: " << timeStr << std::endl;
    
    std::cout << "Signature: " << (signature.empty() ? "Not signed" : signature.substr(0, 16) + "...") << std::endl;
}

std::string Transaction::serialize() const {
    std::stringstream ss;
    ss << txId << "|" << sender << "|" << receiver << "|" 
       << std::fixed << std::setprecision(8) << amount << "|" 
       << timestamp << "|" << signature;
    return ss.str();
}
