# ==================================================
# Makefile for EECS 348 Lab 11 - Matrix Operations
# Student: Joshua Fakunmoju
# Student ID: 3159549
# ==================================================

# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -pedantic -std=c++11 -O2
TARGET = matrix_ops
SRC = matrix_ops.cpp
OBJ = $(SRC:.cpp=.o)

# Default target
all: $(TARGET)

# Create executable
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# Compile source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the program (assumes input file exists)
run: $(TARGET)
	./$(TARGET)

# Debug build with symbols
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

# Clean build artifacts
clean:
	rm -f $(OBJ) $(TARGET) results.txt

# Install (copy to user bin - optional)
install: $(TARGET)
	cp $(TARGET) ~/bin/

# Create a test input file
testfile:
	@echo "3" > input.txt
	@echo "1 2 3" >> input.txt
	@echo "4 5 6" >> input.txt
	@echo "7 8 9" >> input.txt
	@echo "9 8 7" >> input.txt
	@echo "6 5 4" >> input.txt
	@echo "3 2 1" >> input.txt
	@echo "Test input file 'input.txt' created successfully!"

# Show help
help:
	@echo "Available targets:"
	@echo "  all     - Build the program (default)"
	@echo "  run     - Build and run the program"
	@echo "  debug   - Build with debug symbols"
	@echo "  clean   - Remove build artifacts"
	@echo "  testfile- Create a sample input file"
	@echo "  help    - Show this help message"

.PHONY: all run debug clean install testfile help