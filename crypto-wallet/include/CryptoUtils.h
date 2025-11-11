#ifndef CRYPTOUTILS_H
#define CRYPTOUTILS_H

#include <string>
#include <vector>

class CryptoUtils {
public:
    // SHA-256 hashing
    static std::string sha256(const std::string& data);
    
    // Generate random hex string (for keys and addresses)
    static std::string generateRandomHex(size_t length);
    
    // Convert string to hex
    static std::string toHex(const std::vector<unsigned char>& data);
    
    // Convert hex to string
    static std::vector<unsigned char> fromHex(const std::string& hex);
    
    // Simple signature generation (simplified for demo)
    static std::string signData(const std::string& data, const std::string& privateKey);
    
    // Simple signature verification (simplified for demo)
    static bool verifySignature(const std::string& data, const std::string& signature, const std::string& publicKey);
};

#endif // CRYPTOUTILS_H
