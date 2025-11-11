# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./include
LDFLAGS = -lssl -lcrypto

# Directories
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Target executable
TARGET = $(BIN_DIR)/crypto_wallet

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(BIN_DIR)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build successful! Executable: $(TARGET)"

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Clean complete!"

# Run the program
run: all
	./$(TARGET)

# Install OpenSSL (for development environments)
install-deps:
	@echo "Installing OpenSSL development libraries..."
	@if command -v dnf > /dev/null; then \
		sudo dnf install -y openssl-devel; \
	elif command -v apt-get > /dev/null; then \
		sudo apt-get install -y libssl-dev; \
	elif command -v yum > /dev/null; then \
		sudo yum install -y openssl-devel; \
	else \
		echo "Package manager not found. Please install OpenSSL development libraries manually."; \
	fi

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build the project (default)"
	@echo "  clean        - Remove build files"
	@echo "  run          - Build and run the program"
	@echo "  install-deps - Install OpenSSL dependencies"
	@echo "  help         - Show this help message"

.PHONY: all clean run install-deps help directories
