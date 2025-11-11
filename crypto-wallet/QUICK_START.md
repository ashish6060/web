# Quick Start Guide

## Build and Run

```bash
cd /vercel/sandbox/crypto-wallet
make
./bin/crypto_wallet
```

## Quick Test

```bash
./test_wallet.sh
```

## Run Demo

```bash
./demo.sh
```

## Common Operations

### 1. Create Your First Wallet
- Select option `1` from the menu
- Note your wallet address and keys

### 2. Mine Your First Block (Earn Coins)
- Select option `6` (Mine Pending Transactions)
- Choose your wallet as the miner
- You'll earn 50 coins as mining reward

### 3. Send a Transaction
- Create at least 2 wallets first
- Mine a block to get coins
- Select option `4` (Send Transaction)
- Choose sender and receiver wallets
- Enter amount to send
- Transaction is added to pending pool

### 4. Mine Transaction Block
- Select option `6` again
- Choose a miner wallet
- Block is mined with your transaction
- Balances are updated

### 5. View Results
- Option `3`: View all wallet balances
- Option `7`: View entire blockchain
- Option `8`: Validate blockchain
- Option `9`: View transaction history

## Example Session

```
1. Create Wallet A
2. Create Wallet B
3. Mine block (Wallet A) → A gets 50 coins
4. Send 25 coins from A to B
5. Mine block (Wallet B) → B gets 50 + 25 = 75 coins, A has 25 coins
6. View blockchain to see all transactions
```

## File Operations

### Save Wallet
- Option `10`: Save wallet to file
- Enter filename (e.g., `my_wallet.txt`)

### Load Wallet
- Option `11`: Load wallet from file
- Enter filename

## Troubleshooting

### Build Errors
```bash
make clean
make install-deps
make
```

### OpenSSL Not Found
```bash
sudo dnf install -y openssl-devel
```

### Permission Denied
```bash
chmod +x bin/crypto_wallet
```

## Key Concepts

- **Mining**: Process of creating new blocks and earning rewards
- **Pending Transactions**: Transactions waiting to be included in a block
- **Proof-of-Work**: Mining algorithm that requires computational work
- **Blockchain**: Chain of blocks containing all transactions
- **Digital Signature**: Cryptographic proof of transaction authenticity

## Security Notes

⚠️ **Keep your private keys secret!**
- Private keys are shown only once when creating a wallet
- Save wallets to files for backup
- Never share private keys with anyone

## Performance

- **Mining Time**: ~1-5 seconds per block (difficulty 2)
- **Transaction Speed**: Instant (added to pending pool)
- **Blockchain Size**: Grows with each block

## Next Steps

1. Experiment with multiple wallets
2. Try different transaction amounts
3. View the blockchain structure
4. Validate blockchain integrity
5. Save and load wallets

Enjoy exploring blockchain technology! 🚀
