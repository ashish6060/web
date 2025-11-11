# Cryptocurrency Wallet Examples

## Example 1: Basic Wallet Creation and Mining

### Scenario
Create a wallet and mine your first block to earn coins.

### Steps
```
1. Start the application: ./bin/crypto_wallet
2. Select option 1: Create New Wallet
3. Note your wallet address (e.g., a1b2c3d4e5f6...)
4. Select option 6: Mine Pending Transactions
5. Choose wallet 1 as the miner
6. Wait for mining to complete (~2-5 seconds)
7. Select option 2: View Wallet Information
8. Choose wallet 1
9. See your balance: 50.00000000 coins
```

### Expected Output
```
Mining block 1...
Block mined! Hash: 00a1b2c3d4e5f6...
Nonce: 1234

✓ Mining complete! New balance: 50.00000000 coins
```

---

## Example 2: Sending Transactions Between Wallets

### Scenario
Create two wallets, mine coins, and send a transaction.

### Steps
```
1. Create Wallet A (option 1)
2. Create Wallet B (option 1)
3. Mine block with Wallet A as miner (option 6)
   - Wallet A now has 50 coins
4. Send 25 coins from A to B (option 4)
   - Select sender: Wallet 1 (A)
   - Select receiver: Wallet 2 (B)
   - Enter amount: 25
5. View pending transactions (option 5)
   - See your transaction waiting to be mined
6. Mine block with Wallet B as miner (option 6)
   - Wallet B mines the block and earns 50 coins reward
7. View all wallets (option 3)
   - Wallet A: 25 coins (50 - 25 sent)
   - Wallet B: 75 coins (50 reward + 25 received)
```

### Transaction Flow
```
Initial State:
  Wallet A: 0 coins
  Wallet B: 0 coins

After Mining Block 1 (Miner: A):
  Wallet A: 50 coins
  Wallet B: 0 coins

After Transaction (A → B: 25 coins):
  Pending: A sends 25 to B

After Mining Block 2 (Miner: B):
  Wallet A: 25 coins
  Wallet B: 75 coins (50 reward + 25 received)
```

---

## Example 3: Multiple Transactions and Mining

### Scenario
Complex scenario with multiple wallets and transactions.

### Steps
```
1. Create 3 wallets (A, B, C)
2. Mine block (Miner: A) → A: 50 coins
3. Send 20 coins: A → B
4. Send 15 coins: A → C
5. Mine block (Miner: B) → B: 70 coins (50 + 20)
6. Send 30 coins: B → C
7. Mine block (Miner: C) → C: 95 coins (50 + 15 + 30)
8. View blockchain (option 7) to see all transactions
```

### Final Balances
```
Wallet A: 15 coins (50 - 20 - 15)
Wallet B: 40 coins (50 + 20 - 30)
Wallet C: 95 coins (50 + 15 + 30)
Total: 150 coins (3 blocks × 50 reward)
```

---

## Example 4: Blockchain Validation

### Scenario
Verify the integrity of the blockchain.

### Steps
```
1. Perform several transactions (as in Example 3)
2. Select option 7: View Blockchain
   - See all blocks with their hashes
   - Notice how each block references the previous hash
3. Select option 8: Validate Blockchain
   - System checks:
     ✓ Each block's hash is valid
     ✓ Previous hash links are correct
     ✓ Proof-of-work is satisfied
   - Output: "✓ Blockchain is VALID!"
```

### Blockchain Structure
```
Block 0 (Genesis):
  Hash: abc123...
  Previous: 0
  Transactions: GENESIS → GENESIS (0 coins)

Block 1:
  Hash: 00def456...
  Previous: abc123...
  Transactions: SYSTEM → Wallet A (50 coins)

Block 2:
  Hash: 00789ghi...
  Previous: 00def456...
  Transactions:
    - Wallet A → Wallet B (20 coins)
    - SYSTEM → Wallet B (50 coins reward)
```

---

## Example 5: Wallet Persistence

### Scenario
Save a wallet to a file and load it later.

### Steps
```
1. Create a wallet (option 1)
2. Mine some coins (option 6)
3. Save wallet to file (option 10)
   - Enter filename: my_wallet.txt
   - Output: "✓ Wallet saved successfully"
4. Exit the application (option 0)
5. Restart the application
6. Load wallet from file (option 11)
   - Enter filename: my_wallet.txt
   - Output: "✓ Wallet loaded successfully"
7. View wallet information (option 2)
   - See your restored wallet with address and keys
```

### Wallet File Format
```
ADDRESS:a1b2c3d4e5f6789...
PUBLIC_KEY:1a2b3c4d5e6f7g8h9i0j...
PRIVATE_KEY:9z8y7x6w5v4u3t2s1r0q...
BALANCE:50.00000000
```

---

## Example 6: Transaction History

### Scenario
View complete transaction history for a wallet.

### Steps
```
1. Create Wallet A and B
2. Perform multiple transactions:
   - Mine block (A)
   - A → B: 10 coins
   - Mine block (B)
   - B → A: 5 coins
   - Mine block (A)
3. View transaction history (option 9)
   - Select Wallet A
   - See all transactions involving Wallet A:
     * Received 50 coins from SYSTEM (mining)
     * Sent 10 coins to Wallet B
     * Received 5 coins from Wallet B
     * Received 50 coins from SYSTEM (mining)
```

### Transaction History Output
```
========== TRANSACTION HISTORY ==========

Transaction 1:
  Transaction ID: abc123...
  From: SYSTEM
  To: a1b2c3d4... (Wallet A)
  Amount: 50.00000000
  Timestamp: 2025-11-11 14:30:15

Transaction 2:
  Transaction ID: def456...
  From: a1b2c3d4... (Wallet A)
  To: e5f6g7h8... (Wallet B)
  Amount: 10.00000000
  Timestamp: 2025-11-11 14:31:22

Transaction 3:
  Transaction ID: ghi789...
  From: e5f6g7h8... (Wallet B)
  To: a1b2c3d4... (Wallet A)
  Amount: 5.00000000
  Timestamp: 2025-11-11 14:32:45
```

---

## Example 7: Understanding Mining Difficulty

### Scenario
Observe how proof-of-work mining works.

### Mining Process
```
Mining block 1...
  Trying nonce: 1 → Hash: a1b2c3d4... (doesn't start with 00)
  Trying nonce: 2 → Hash: e5f6g7h8... (doesn't start with 00)
  Trying nonce: 3 → Hash: i9j0k1l2... (doesn't start with 00)
  ...
  Trying nonce: 1234 → Hash: 00m3n4o5... (starts with 00! ✓)

Block mined! Hash: 00m3n4o5...
Nonce: 1234
```

### Difficulty Levels
```
Difficulty 1: Hash must start with "0"
  - Average attempts: ~16
  - Time: <1 second

Difficulty 2: Hash must start with "00"
  - Average attempts: ~256
  - Time: 1-5 seconds

Difficulty 3: Hash must start with "000"
  - Average attempts: ~4,096
  - Time: 10-30 seconds

Difficulty 4: Hash must start with "0000"
  - Average attempts: ~65,536
  - Time: 2-5 minutes
```

---

## Example 8: Error Handling

### Scenario
Common errors and how to handle them.

### Insufficient Balance
```
Action: Send 100 coins when you only have 50
Output: "✗ Insufficient balance. Current balance: 50.00000000 coins"
Solution: Mine more blocks or receive coins from others
```

### Invalid Wallet Selection
```
Action: Select wallet 5 when only 2 wallets exist
Output: "✗ Invalid wallet selection."
Solution: Choose a valid wallet number (1-2)
```

### No Pending Transactions
```
Action: Try to mine when no transactions are pending
Output: "No pending transactions to mine."
Note: Mining still creates a block with only the reward transaction
```

### Same Wallet Transfer
```
Action: Try to send coins to the same wallet
Output: "✗ Cannot send to the same wallet."
Solution: Select a different receiver wallet
```

---

## Example 9: Advanced Workflow

### Scenario
Complete cryptocurrency ecosystem simulation.

### Setup
```
1. Create 5 wallets (Alice, Bob, Charlie, Diana, Eve)
2. Mine initial blocks to distribute coins
3. Simulate a trading network
```

### Trading Network
```
Round 1:
  - Alice mines → 50 coins
  - Alice → Bob: 20 coins
  - Alice → Charlie: 15 coins
  - Bob mines → 70 coins (50 + 20)

Round 2:
  - Bob → Diana: 30 coins
  - Charlie → Eve: 10 coins
  - Diana mines → 80 coins (50 + 30)

Round 3:
  - Eve → Alice: 5 coins
  - Diana → Bob: 25 coins
  - Charlie mines → 60 coins (50 + 10)
```

### Final Network State
```
Total Blocks: 6 (1 genesis + 5 mined)
Total Coins: 250 (5 blocks × 50 reward)
Total Transactions: 7

Wallet Balances:
  Alice: 20 coins
  Bob: 65 coins
  Charlie: 55 coins
  Diana: 55 coins
  Eve: 55 coins
```

---

## Tips and Best Practices

### 1. Always Mine First
Before sending transactions, mine at least one block to have coins.

### 2. Track Your Wallets
Keep a note of which wallet number corresponds to which address.

### 3. Save Important Wallets
Use option 10 to save wallets with significant balances.

### 4. Verify Transactions
Use option 5 to check pending transactions before mining.

### 5. Validate Regularly
Use option 8 to ensure blockchain integrity.

### 6. Monitor Balances
Use option 3 to view all wallet balances at once.

### 7. Review History
Use option 9 to audit transaction history.

---

## Performance Benchmarks

### Mining Performance
```
Difficulty 2 (default):
  - Average time: 2-5 seconds
  - Average nonce: 100-500

With 1 transaction:
  - Time: 2-5 seconds

With 10 transactions:
  - Time: 2-6 seconds
```

### Transaction Processing
```
Create transaction: <1ms
Sign transaction: <1ms
Add to pending pool: <1ms
Verify signature: <1ms
```

### Blockchain Operations
```
Get balance: <1ms (scans all blocks)
Validate chain: <10ms (validates all blocks)
Get history: <5ms (scans all transactions)
```

---

## Troubleshooting Guide

### Problem: Compilation Errors
```bash
make clean
sudo dnf install -y openssl-devel gcc-c++
make
```

### Problem: Segmentation Fault
```
Cause: Usually memory access issues
Solution: Rebuild with debug symbols
  g++ -g -std=c++17 ... (add -g flag)
  gdb ./bin/crypto_wallet
```

### Problem: OpenSSL Warnings
```
Warning: SHA256_Init is deprecated
Impact: None (warnings only, functionality works)
Solution: Ignore or upgrade to OpenSSL 3.0 EVP API
```

---

Happy blockchain development! 🚀
