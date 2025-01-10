# Compiler instellingen
CXX = g++
INCLUDES = -I. -I$(BUILD_DIR) -Ilex.src
BASIC_FLAGS = -Wall -Wextra -std=c++17 $(INCLUDES)

# Directories
BUILD_DIR = build
BIN_DIR = bin
$(shell mkdir -p $(BUILD_DIR) $(BIN_DIR))

# Output executable
COMPILER = $(BIN_DIR)/compiler

# Debug of release build
debug:
	$(MAKE) build_compiler EXTRA_FLAGS="-g -DDEBUG -O0 -DYYDEBUG=1" BISON_DEBUG="-v --report=all -Wcounterexamples"

release:
	$(MAKE) build_compiler EXTRA_FLAGS="-O3 -DNDEBUG"

# Standaard is release
all: release

# Hoofdtarget voor het bouwen van de compiler
build_compiler: generate_parser compile_files link_compiler

# Parser genereren
generate_parser:
	@echo "Generating parser..."
	bison -d $(BISON_DEBUG) -o $(BUILD_DIR)/yaccfile.tab.cpp yaccfile.grm
	flex --header-file=$(BUILD_DIR)/lexer.h -o $(BUILD_DIR)/lex.yy.cpp lex.src/lexfile.lex

# Alle source files compileren
compile_files:
	@echo "Compiling source files..."
	$(CXX) $(BASIC_FLAGS) $(EXTRA_FLAGS) -c compiler_main.cpp -o $(BUILD_DIR)/compiler_main.o
	$(CXX) $(BASIC_FLAGS) $(EXTRA_FLAGS) -c ast.cpp -o $(BUILD_DIR)/ast.o
	$(CXX) $(BASIC_FLAGS) $(EXTRA_FLAGS) -c type_checker.cpp -o $(BUILD_DIR)/type_checker.o
	$(CXX) $(BASIC_FLAGS) $(EXTRA_FLAGS) -c interpreter.cpp -o $(BUILD_DIR)/interpreter.o
	$(CXX) $(BASIC_FLAGS) $(EXTRA_FLAGS) -c $(BUILD_DIR)/lex.yy.cpp -o $(BUILD_DIR)/lex.yy.o
	$(CXX) $(BASIC_FLAGS) $(EXTRA_FLAGS) -c $(BUILD_DIR)/yaccfile.tab.cpp -o $(BUILD_DIR)/yaccfile.tab.o

# Linken naar final executable
link_compiler:
	@echo "Linking compiler..."
	$(CXX) $(BASIC_FLAGS) $(EXTRA_FLAGS) \
		$(BUILD_DIR)/compiler_main.o \
		$(BUILD_DIR)/ast.o \
		$(BUILD_DIR)/type_checker.o \
		$(BUILD_DIR)/interpreter.o \
		$(BUILD_DIR)/lex.yy.o \
		$(BUILD_DIR)/yaccfile.tab.o \
		-o $(COMPILER)

# Opruimen
clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(BIN_DIR)
	rm -f *~

# Tests - gebruikt de bestaande build
test:
	@echo "Running tests..."
	@for file in inputFiles/testfiles/*.rs; do \
		echo "Testing $$file"; \
		$(COMPILER) $$file; \
		echo "\n--------------------------------\n"; \
	done

.PHONY: all clean debug release test build_compiler generate_parser compile_files link_compiler




