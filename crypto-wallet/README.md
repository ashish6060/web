# Cryptocurrency Wallet Digital Wallet with Transaction Management

A comprehensive cryptocurrency wallet system implemented in C++ with blockchain technology, transaction management, and cryptographic security features.

## Features

### 🔐 Wallet Management
- **Generate New Wallets**: Create wallets with unique public/private key pairs
- **Secure Key Generation**: 256-bit private keys with SHA-256 derived public keys
- **Address Generation**: Unique wallet addresses derived from public keys
- **Balance Tracking**: Real-time balance calculation from blockchain
- **Wallet Persistence**: Save and load wallets from files

### 💸 Transaction Management
- **Create Transactions**: Send cryptocurrency between wallets
- **Digital Signatures**: Sign transactions with private keys
- **Transaction Verification**: Verify transaction authenticity
- **Transaction History**: View complete transaction history per wallet
- **Pending Transaction Pool**: Queue transactions before mining

### ⛏️ Blockchain Features
- **Proof-of-Work Mining**: Configurable difficulty mining algorithm
- **Block Creation**: Mine blocks with pending transactions
- **Mining Rewards**: Miners receive rewards for mining blocks
- **Chain Validation**: Verify blockchain integrity
- **Genesis Block**: Automatic initialization with genesis block

### 🔒 Security Features
- **SHA-256 Hashing**: Secure hashing for addresses and blocks
- **Digital Signatures**: Transaction signing and verification
- **Private Key Protection**: Secure private key storage
- **Chain Integrity**: Cryptographic linking of blocks

## Project Structure

```
crypto-wallet/
├── src/
│   ├── main.cpp           # CLI interface and main application
│   ├── Wallet.cpp         # Wallet implementation
│   ├── Transaction.cpp    # Transaction handling
│   ├── Blockchain.cpp     # Blockchain and block implementation
│   └── CryptoUtils.cpp    # Cryptographic utilities
├── include/
│   ├── Wallet.h           # Wallet header
│   ├── Transaction.h      # Transaction header
│   ├── Blockchain.h       # Blockchain header
│   └── CryptoUtils.h      # Crypto utilities header
├── Makefile               # Build configuration
└── README.md              # This file
```

## Requirements

- **C++ Compiler**: g++ with C++17 support
- **OpenSSL**: OpenSSL development libraries for cryptographic functions
- **Operating System**: Linux, macOS, or Windows (with MinGW)

## Installation

### 1. Install Dependencies

#### Amazon Linux 2023 / RHEL / CentOS / Fedora:
```bash
sudo dnf install -y openssl-devel gcc-c++ make
```

#### Ubuntu / Debian:
```bash
sudo apt-get update
sudo apt-get install -y libssl-dev g++ make
```

#### macOS:
```bash
brew install openssl
```

Or use the Makefile helper:
```bash
make install-deps
```

### 2. Build the Project

```bash
cd crypto-wallet
make
```

This will:
- Create necessary directories (`obj/` and `bin/`)
- Compile all source files
- Link with OpenSSL libraries
- Generate the executable at `bin/crypto_wallet`

### 3. Run the Application

```bash
make run
```

Or directly:
```bash
./bin/crypto_wallet
```

## Usage Guide

### Main Menu Options

1. **Create New Wallet**: Generate a new wallet with keys and address
2. **View Wallet Information**: Display wallet details and balance
3. **View All Wallets**: List all created wallets
4. **Send Transaction**: Create and sign a transaction between wallets
5. **View Pending Transactions**: Show transactions waiting to be mined
6. **Mine Pending Transactions**: Mine a new block with pending transactions
7. **View Blockchain**: Display the entire blockchain
8. **Validate Blockchain**: Verify blockchain integrity
9. **View Transaction History**: Show transaction history for a wallet
10. **Save Wallet to File**: Export wallet to a file
11. **Load Wallet from File**: Import wallet from a file
0. **Exit**: Close the application

### Example Workflow

1. **Create Two Wallets**:
   - Select option 1 twice to create two wallets
   - Note the addresses and initial balances (0 coins)

2. **Mine Initial Coins**:
   - Select option 6 (Mine Pending Transactions)
   - Choose wallet 1 as the miner
   - Wallet 1 receives 50 coins as mining reward

3. **Send Transaction**:
   - Select option 4 (Send Transaction)
   - Choose wallet 1 as sender
   - Choose wallet 2 as receiver
   - Enter amount (e.g., 25 coins)
   - Transaction is added to pending pool

4. **Mine Transaction**:
   - Select option 6 (Mine Pending Transactions)
   - Choose a miner wallet
   - Block is mined with the transaction
   - Balances are updated

5. **View Results**:
   - Select option 3 to view all wallet balances
   - Select option 7 to view the blockchain
   - Select option 9 to view transaction history

## Technical Details

### Cryptographic Implementation

- **Hashing Algorithm**: SHA-256 (OpenSSL)
- **Key Length**: 256 bits (64 hex characters)
- **Address Length**: 160 bits (40 hex characters)
- **Signature Scheme**: Simplified HMAC-based (demo purposes)

### Blockchain Parameters

- **Default Difficulty**: 2 (configurable)
- **Mining Reward**: 50 coins (configurable)
- **Block Structure**: Index, Timestamp, Transactions, Previous Hash, Hash, Nonce
- **Proof-of-Work**: Hash must start with N zeros (N = difficulty)

### Transaction Structure

- **Transaction ID**: SHA-256 hash of transaction data
- **Fields**: Sender, Receiver, Amount, Timestamp, Signature
- **Validation**: Signature verification and balance checking

## Building and Cleaning

### Build Commands

```bash
make              # Build the project
make clean        # Remove build files
make run          # Build and run
make install-deps # Install OpenSSL dependencies
make help         # Show available commands
```

### Manual Compilation

```bash
g++ -std=c++17 -Wall -Wextra -I./include \
    src/main.cpp src/Wallet.cpp src/Transaction.cpp \
    src/Blockchain.cpp src/CryptoUtils.cpp \
    -o crypto_wallet -lssl -lcrypto
```

## Security Considerations

⚠️ **Important**: This is a demonstration project for educational purposes.

- **Not Production-Ready**: Simplified cryptography for learning
- **Private Key Storage**: Keys stored in plain text files
- **Signature Scheme**: Uses simplified HMAC instead of ECDSA
- **No Network Layer**: Single-node blockchain only
- **No Consensus**: No distributed consensus mechanism

For production use, implement:
- Proper ECDSA or Ed25519 signatures
- Encrypted key storage
- Peer-to-peer networking
- Consensus algorithms (PoW, PoS, etc.)
- Transaction fees and gas limits
- Smart contract support

## Troubleshooting

### OpenSSL Not Found

If you get linking errors about OpenSSL:

```bash
# Install OpenSSL development libraries
make install-deps

# Or manually specify OpenSSL path
export LDFLAGS="-L/usr/local/opt/openssl/lib"
export CPPFLAGS="-I/usr/local/opt/openssl/include"
make
```

### Compilation Errors

Ensure you have:
- C++17 compatible compiler (g++ 7.0+)
- OpenSSL development headers
- Make utility installed

### Runtime Errors

- **Insufficient Balance**: Mine blocks to earn coins first
- **Invalid Wallet**: Create wallets before transactions
- **File Not Found**: Check file paths for save/load operations

## Future Enhancements

- [ ] Implement proper ECDSA signatures
- [ ] Add encrypted wallet storage
- [ ] Implement transaction fees
- [ ] Add multi-signature support
- [ ] Create REST API interface
- [ ] Add peer-to-peer networking
- [ ] Implement consensus mechanisms
- [ ] Add smart contract support
- [ ] Create GUI interface
- [ ] Add database persistence

## License

This project is provided as-is for educational purposes.

## Author

Created as a demonstration of blockchain and cryptocurrency concepts in C++.

## Contributing

Feel free to fork, modify, and enhance this project for learning purposes.

---

**Happy Coding! 🚀**
