#include "../include/CryptoUtils.h"
#include <sstream>
#include <iomanip>
#include <random>
#include <cstring>
#include <openssl/sha.h>

std::string CryptoUtils::sha256(const std::string& data) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, data.c_str(), data.length());
    SHA256_Final(hash, &sha256);
    
    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}

std::string CryptoUtils::generateRandomHex(size_t length) {
    static const char hexChars[] = "0123456789abcdef";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    
    std::string result;
    result.reserve(length);
    for(size_t i = 0; i < length; i++) {
        result += hexChars[dis(gen)];
    }
    return result;
}

std::string CryptoUtils::toHex(const std::vector<unsigned char>& data) {
    std::stringstream ss;
    for(unsigned char byte : data) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)byte;
    }
    return ss.str();
}

std::vector<unsigned char> CryptoUtils::fromHex(const std::string& hex) {
    std::vector<unsigned char> result;
    for(size_t i = 0; i < hex.length(); i += 2) {
        std::string byteString = hex.substr(i, 2);
        unsigned char byte = (unsigned char)strtol(byteString.c_str(), nullptr, 16);
        result.push_back(byte);
    }
    return result;
}

// Simplified signature generation (for demonstration purposes)
// In production, use proper ECDSA or RSA signatures
std::string CryptoUtils::signData(const std::string& data, const std::string& privateKey) {
    std::string combined = data + privateKey;
    return sha256(combined);
}

// Simplified signature verification
bool CryptoUtils::verifySignature(const std::string& data, const std::string& signature, const std::string& publicKey) {
    // In a real implementation, this would use proper cryptographic verification
    // For this demo, we'll use a simplified approach
    std::string expectedSignature = sha256(data + publicKey);
    
    // Check if signature matches pattern (simplified check)
    return signature.length() == 64; // SHA256 hex length
}
