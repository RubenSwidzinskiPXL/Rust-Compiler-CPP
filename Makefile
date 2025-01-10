# ===================================
# Compiler Configuration
# ===================================
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -g -DYYDEBUG=1
INCLUDES = -I. -Ilex.src -I$(BUILD_DIR)
LDFLAGS = 

# ===================================
# Directory Structure
# ===================================
LEX_DIR = lex.src
BUILD_DIR = build
BIN_DIR = bin

# Create build directories if they don't exist
$(shell mkdir -p $(BUILD_DIR) $(BIN_DIR))

# ===================================
# Output Executable
# ===================================
COMPILER = $(BIN_DIR)/compiler

# ===================================
# Source Files
# ===================================
# Core compiler components
CORE_SOURCES = \
	compiler_main.cpp \
	compiler_utils.cpp \
	ast.cpp \
	type_checker.cpp \
	interpreter.cpp

# Generated parser/lexer files
GENERATED_SOURCES = \
	$(BUILD_DIR)/lex.yy.cpp \
	$(BUILD_DIR)/yaccfile.tab.cpp

# ===================================
# Object Files
# ===================================
CORE_OBJECTS = $(CORE_SOURCES:%.cpp=$(BUILD_DIR)/%.o)
GENERATED_OBJECTS = $(GENERATED_SOURCES:%.cpp=%.o)

# ===================================
# Tools & Their Input Files
# ===================================
FLEX = flex
FLEX_INPUT = $(LEX_DIR)/lexfile.lex

BISON = bison
BISON_FLAGS = -d -v --report=all -Wcounterexamples
BISON_INPUT = yaccfile.grm

# ===================================
# Main Targets
# ===================================
.PHONY: all clean

all: $(COMPILER)

# ===================================
# Build Rules
# ===================================
# Main compiler executable
$(COMPILER): $(CORE_OBJECTS) $(GENERATED_OBJECTS)
	@echo "Linking compiler..."
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $^ $(LDFLAGS)

# Generate lexer
$(BUILD_DIR)/lex.yy.cpp: $(FLEX_INPUT) $(BUILD_DIR)/yaccfile.tab.hpp
	@echo "Generating lexer..."
	@$(FLEX) -o $@ $<

# Generate parser
$(BUILD_DIR)/yaccfile.tab.cpp $(BUILD_DIR)/yaccfile.tab.hpp: $(BISON_INPUT)
	@echo "Generating parser..."
	@$(BISON) $(BISON_FLAGS) -o $(BUILD_DIR)/yaccfile.tab.cpp $<

# Compile core source files
$(BUILD_DIR)/%.o: %.cpp $(BUILD_DIR)/yaccfile.tab.hpp
	@echo "Compiling $<..."
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Compile generated source files
$(BUILD_DIR)/%.o: $(BUILD_DIR)/%.cpp
	@echo "Compiling $<..."
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# ===================================
# Cleanup
# ===================================
clean:
	@echo "Cleaning build files..."
	@rm -rf $(BUILD_DIR)
	@rm -rf $(BIN_DIR)
	@rm -f *~ $(LEX_DIR)/*~

# ===================================
# Development Helpers
# ===================================
.PHONY: debug rebuild

# Build with debug symbols
debug: CXXFLAGS += -g -DDEBUG
debug: all

# Full rebuild
rebuild: clean all

# ===================================
# Testing
# ===================================
.PHONY: test test_files

# Run all test files
test: debug test_files

test_files:
	@echo "Running test files..."
	@for file in inputFiles/testfiles/*.rs; do \
		echo "\nTesting $$file:"; \
		$(COMPILER) --interpret "$$file" || echo "Test $$file failed"; \
		echo "====================================================\n"; \
	done




