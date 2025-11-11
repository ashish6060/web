#!/bin/bash

# Comprehensive demo of the Cryptocurrency Wallet System
# This script demonstrates all major features

echo "╔════════════════════════════════════════════╗"
echo "║   CRYPTOCURRENCY WALLET DEMO               ║"
echo "╚════════════════════════════════════════════╝"
echo ""
echo "This demo will showcase:"
echo "  1. Creating wallets"
echo "  2. Mining blocks to earn coins"
echo "  3. Sending transactions"
echo "  4. Viewing blockchain"
echo "  5. Validating blockchain integrity"
echo ""
echo "Press Enter to start the demo..."
read

# Create demo input sequence
cat > demo_input.txt << 'EOF'
1

1

1

3

6
1

3

4
1
2
25

5

6
2

3

7

8

9
1

9
2

2
1

0
EOF

echo "Running demo..."
echo ""

./bin/crypto_wallet < demo_input.txt

# Clean up
rm -f demo_input.txt

echo ""
echo "╔════════════════════════════════════════════╗"
echo "║          DEMO COMPLETED                    ║"
echo "╚════════════════════════════════════════════╝"
echo ""
echo "Demo sequence executed:"
echo "  ✓ Created 3 wallets"
echo "  ✓ Mined initial block (Wallet 1 earned 50 coins)"
echo "  ✓ Sent 25 coins from Wallet 1 to Wallet 2"
echo "  ✓ Mined transaction block (Wallet 2 earned 50 coins)"
echo "  ✓ Displayed blockchain with all blocks"
echo "  ✓ Validated blockchain integrity"
echo "  ✓ Viewed transaction histories"
echo ""
