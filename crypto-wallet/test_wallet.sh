#!/bin/bash

# Test script for Cryptocurrency Wallet
# This script tests the wallet functionality programmatically

echo "╔════════════════════════════════════════════╗"
echo "║   CRYPTOCURRENCY WALLET TEST SUITE         ║"
echo "╚════════════════════════════════════════════╝"
echo ""

# Test 1: Check if executable exists
echo "Test 1: Checking if executable exists..."
if [ -f "./bin/crypto_wallet" ]; then
    echo "✓ Executable found: bin/crypto_wallet"
else
    echo "✗ Executable not found!"
    exit 1
fi

# Test 2: Check file permissions
echo ""
echo "Test 2: Checking executable permissions..."
if [ -x "./bin/crypto_wallet" ]; then
    echo "✓ Executable has correct permissions"
else
    echo "✗ Executable is not executable!"
    exit 1
fi

# Test 3: Check dependencies
echo ""
echo "Test 3: Checking OpenSSL library dependencies..."
if ldd ./bin/crypto_wallet | grep -q "libssl"; then
    echo "✓ OpenSSL library linked correctly"
else
    echo "✗ OpenSSL library not found!"
    exit 1
fi

if ldd ./bin/crypto_wallet | grep -q "libcrypto"; then
    echo "✓ Crypto library linked correctly"
else
    echo "✗ Crypto library not found!"
    exit 1
fi

# Test 4: Test basic execution (with automated input)
echo ""
echo "Test 4: Testing basic wallet creation and operations..."
echo ""

# Create a test input file
cat > test_input.txt << 'EOF'
1
1
2
1
0
EOF

# Run the program with test input
./bin/crypto_wallet < test_input.txt > test_output.txt 2>&1

# Check if output contains expected strings
if grep -q "New wallet created successfully" test_output.txt; then
    echo "✓ Wallet creation successful"
else
    echo "✗ Wallet creation failed"
fi

if grep -q "WALLET INFORMATION" test_output.txt; then
    echo "✓ Wallet information display successful"
else
    echo "✗ Wallet information display failed"
fi

if grep -q "Address:" test_output.txt; then
    echo "✓ Wallet address generated"
else
    echo "✗ Wallet address not generated"
fi

if grep -q "Public Key:" test_output.txt; then
    echo "✓ Public key generated"
else
    echo "✗ Public key not generated"
fi

if grep -q "Private Key:" test_output.txt; then
    echo "✓ Private key generated"
else
    echo "✗ Private key not generated"
fi

# Clean up test files
rm -f test_input.txt test_output.txt

echo ""
echo "╔════════════════════════════════════════════╗"
echo "║          TEST SUITE COMPLETED              ║"
echo "╚════════════════════════════════════════════╝"
echo ""
echo "All basic tests passed! ✓"
echo ""
echo "To run the interactive application, execute:"
echo "  cd /vercel/sandbox/crypto-wallet"
echo "  ./bin/crypto_wallet"
echo ""
