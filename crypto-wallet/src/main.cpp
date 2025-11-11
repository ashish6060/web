#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include "../include/Wallet.h"
#include "../include/Transaction.h"
#include "../include/Blockchain.h"

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void displayMenu() {
    std::cout << "\n╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║   CRYPTOCURRENCY WALLET SYSTEM             ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    std::cout << "\n1.  Create New Wallet" << std::endl;
    std::cout << "2.  View Wallet Information" << std::endl;
    std::cout << "3.  View All Wallets" << std::endl;
    std::cout << "4.  Send Transaction" << std::endl;
    std::cout << "5.  View Pending Transactions" << std::endl;
    std::cout << "6.  Mine Pending Transactions" << std::endl;
    std::cout << "7.  View Blockchain" << std::endl;
    std::cout << "8.  Validate Blockchain" << std::endl;
    std::cout << "9.  View Transaction History" << std::endl;
    std::cout << "10. Save Wallet to File" << std::endl;
    std::cout << "11. Load Wallet from File" << std::endl;
    std::cout << "0.  Exit" << std::endl;
    std::cout << "\nEnter your choice: ";
}

int main() {
    Blockchain blockchain(2, 50.0); // Difficulty 2, Mining reward 50 coins
    std::vector<std::shared_ptr<Wallet>> wallets;
    
    int choice;
    bool running = true;
    
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Welcome to Cryptocurrency Wallet System  ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    std::cout << "\nInitializing blockchain..." << std::endl;
    
    while (running) {
        displayMenu();
        std::cin >> choice;
        
        // Clear input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: { // Create New Wallet
                auto wallet = std::make_shared<Wallet>();
                wallets.push_back(wallet);
                std::cout << "\n✓ New wallet created successfully!" << std::endl;
                wallet->display();
                break;
            }
            
            case 2: { // View Wallet Information
                if (wallets.empty()) {
                    std::cout << "\n✗ No wallets available. Create a wallet first." << std::endl;
                    break;
                }
                
                std::cout << "\nSelect wallet (1-" << wallets.size() << "): ";
                int walletIndex;
                std::cin >> walletIndex;
                
                if (walletIndex < 1 || walletIndex > (int)wallets.size()) {
                    std::cout << "✗ Invalid wallet selection." << std::endl;
                    break;
                }
                
                auto wallet = wallets[walletIndex - 1];
                double balance = blockchain.getBalance(wallet->getAddress());
                wallet->setBalance(balance);
                wallet->display();
                break;
            }
            
            case 3: { // View All Wallets
                if (wallets.empty()) {
                    std::cout << "\n✗ No wallets available." << std::endl;
                    break;
                }
                
                std::cout << "\n========== ALL WALLETS ==========" << std::endl;
                for (size_t i = 0; i < wallets.size(); i++) {
                    std::cout << "\nWallet #" << (i + 1) << ":" << std::endl;
                    std::cout << "Address: " << wallets[i]->getAddress() << std::endl;
                    double balance = blockchain.getBalance(wallets[i]->getAddress());
                    std::cout << "Balance: " << balance << " coins" << std::endl;
                }
                std::cout << "=================================\n" << std::endl;
                break;
            }
            
            case 4: { // Send Transaction
                if (wallets.size() < 2) {
                    std::cout << "\n✗ Need at least 2 wallets to send a transaction." << std::endl;
                    break;
                }
                
                std::cout << "\nSelect sender wallet (1-" << wallets.size() << "): ";
                int senderIndex;
                std::cin >> senderIndex;
                
                if (senderIndex < 1 || senderIndex > (int)wallets.size()) {
                    std::cout << "✗ Invalid sender wallet." << std::endl;
                    break;
                }
                
                std::cout << "Select receiver wallet (1-" << wallets.size() << "): ";
                int receiverIndex;
                std::cin >> receiverIndex;
                
                if (receiverIndex < 1 || receiverIndex > (int)wallets.size()) {
                    std::cout << "✗ Invalid receiver wallet." << std::endl;
                    break;
                }
                
                if (senderIndex == receiverIndex) {
                    std::cout << "✗ Cannot send to the same wallet." << std::endl;
                    break;
                }
                
                std::cout << "Enter amount: ";
                double amount;
                std::cin >> amount;
                
                if (amount <= 0) {
                    std::cout << "✗ Amount must be positive." << std::endl;
                    break;
                }
                
                auto sender = wallets[senderIndex - 1];
                auto receiver = wallets[receiverIndex - 1];
                
                double senderBalance = blockchain.getBalance(sender->getAddress());
                if (amount > senderBalance) {
                    std::cout << "✗ Insufficient balance. Current balance: " 
                              << senderBalance << " coins" << std::endl;
                    break;
                }
                
                try {
                    Transaction tx(sender->getAddress(), receiver->getAddress(), amount);
                    tx.signTransaction(sender->getPrivateKey());
                    blockchain.addTransaction(tx);
                    std::cout << "\n✓ Transaction created and added to pending pool!" << std::endl;
                    tx.display();
                } catch (const std::exception& e) {
                    std::cout << "✗ Error: " << e.what() << std::endl;
                }
                break;
            }
            
            case 5: { // View Pending Transactions
                auto pending = blockchain.getPendingTransactions();
                if (pending.empty()) {
                    std::cout << "\n✗ No pending transactions." << std::endl;
                } else {
                    std::cout << "\n========== PENDING TRANSACTIONS ==========" << std::endl;
                    for (size_t i = 0; i < pending.size(); i++) {
                        std::cout << "\nTransaction " << (i + 1) << ":" << std::endl;
                        pending[i].display();
                    }
                    std::cout << "==========================================\n" << std::endl;
                }
                break;
            }
            
            case 6: { // Mine Pending Transactions
                if (wallets.empty()) {
                    std::cout << "\n✗ Create a wallet first to receive mining rewards." << std::endl;
                    break;
                }
                
                std::cout << "\nSelect miner wallet (1-" << wallets.size() << "): ";
                int minerIndex;
                std::cin >> minerIndex;
                
                if (minerIndex < 1 || minerIndex > (int)wallets.size()) {
                    std::cout << "✗ Invalid miner wallet." << std::endl;
                    break;
                }
                
                auto miner = wallets[minerIndex - 1];
                std::cout << "\nStarting mining process..." << std::endl;
                blockchain.minePendingTransactions(miner->getAddress());
                
                double newBalance = blockchain.getBalance(miner->getAddress());
                std::cout << "\n✓ Mining complete! New balance: " << newBalance << " coins" << std::endl;
                break;
            }
            
            case 7: { // View Blockchain
                blockchain.display();
                break;
            }
            
            case 8: { // Validate Blockchain
                std::cout << "\nValidating blockchain..." << std::endl;
                bool isValid = blockchain.isChainValid();
                if (isValid) {
                    std::cout << "✓ Blockchain is VALID!" << std::endl;
                } else {
                    std::cout << "✗ Blockchain is INVALID!" << std::endl;
                }
                break;
            }
            
            case 9: { // View Transaction History
                if (wallets.empty()) {
                    std::cout << "\n✗ No wallets available." << std::endl;
                    break;
                }
                
                std::cout << "\nSelect wallet (1-" << wallets.size() << "): ";
                int walletIndex;
                std::cin >> walletIndex;
                
                if (walletIndex < 1 || walletIndex > (int)wallets.size()) {
                    std::cout << "✗ Invalid wallet selection." << std::endl;
                    break;
                }
                
                auto wallet = wallets[walletIndex - 1];
                auto history = blockchain.getTransactionHistory(wallet->getAddress());
                
                if (history.empty()) {
                    std::cout << "\n✗ No transaction history for this wallet." << std::endl;
                } else {
                    std::cout << "\n========== TRANSACTION HISTORY ==========" << std::endl;
                    for (size_t i = 0; i < history.size(); i++) {
                        std::cout << "\nTransaction " << (i + 1) << ":" << std::endl;
                        history[i].display();
                    }
                    std::cout << "=========================================\n" << std::endl;
                }
                break;
            }
            
            case 10: { // Save Wallet to File
                if (wallets.empty()) {
                    std::cout << "\n✗ No wallets available." << std::endl;
                    break;
                }
                
                std::cout << "\nSelect wallet (1-" << wallets.size() << "): ";
                int walletIndex;
                std::cin >> walletIndex;
                
                if (walletIndex < 1 || walletIndex > (int)wallets.size()) {
                    std::cout << "✗ Invalid wallet selection." << std::endl;
                    break;
                }
                
                std::cout << "Enter filename: ";
                std::string filename;
                std::cin >> filename;
                
                auto wallet = wallets[walletIndex - 1];
                if (wallet->saveToFile(filename)) {
                    std::cout << "✓ Wallet saved successfully to " << filename << std::endl;
                } else {
                    std::cout << "✗ Failed to save wallet." << std::endl;
                }
                break;
            }
            
            case 11: { // Load Wallet from File
                std::cout << "\nEnter filename: ";
                std::string filename;
                std::cin >> filename;
                
                auto wallet = std::make_shared<Wallet>();
                if (wallet->loadFromFile(filename)) {
                    wallets.push_back(wallet);
                    std::cout << "✓ Wallet loaded successfully from " << filename << std::endl;
                    wallet->display();
                } else {
                    std::cout << "✗ Failed to load wallet." << std::endl;
                }
                break;
            }
            
            case 0: { // Exit
                std::cout << "\nThank you for using Cryptocurrency Wallet System!" << std::endl;
                running = false;
                break;
            }
            
            default:
                std::cout << "\n✗ Invalid choice. Please try again." << std::endl;
                break;
        }
        
        if (running) {
            std::cout << "\nPress Enter to continue...";
            std::cin.get();
        }
    }
    
    return 0;
}
