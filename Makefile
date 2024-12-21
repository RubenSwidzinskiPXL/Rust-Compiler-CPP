# Define the compiler
CXX = g++
CXXFLAGS = -Ilex.src

# Define the target executables
TARGET_COMPILER = compiler
TARGET_LEXER = lexer
TARGET_PARSER = rust_parser

# Define the source files
SRC_COMPILER = compiler.cpp
SRC_LEXER = lex.src/lexer.cpp lex.yy.cpp yaccfile.tab.cpp

# Define the object files
OBJ_COMPILER = $(SRC_COMPILER:.cpp=.o)
OBJ_LEXER = $(SRC_LEXER:.cpp=.o)
OBJ_PARSER = yaccfile.tab.o lex.yy.o

# Default target
all: $(TARGET_COMPILER) $(TARGET_LEXER) $(TARGET_PARSER)

# Rule to build the compiler executable
$(TARGET_COMPILER): $(OBJ_COMPILER)
	$(CXX) -o $(TARGET_COMPILER) $(OBJ_COMPILER)

# Rule to build the lexer executable
$(TARGET_LEXER): $(OBJ_LEXER)
	$(CXX) -o $(TARGET_LEXER) $(OBJ_LEXER) -lfl

# Rule to build the parser executable
$(TARGET_PARSER): $(OBJ_PARSER)
	$(CXX) -o $(TARGET_PARSER) $(OBJ_PARSER) -lfl

# Rule to build the object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Generate lex.yy.cpp and lex.yy.h with Flex
lex.yy.cpp lex.yy.h: lex.src/lexfile.lex
	flex -o lex.yy.c lex.src/lexfile.lex
	mv lex.yy.c lex.yy.cpp

# Generate yaccfile.tab.cpp with Bison
yaccfile.tab.cpp yaccfile.tab.hpp: yaccfile.grm
	bison -d -o yaccfile.tab.cpp yaccfile.grm

# Explicit rules to build object files
lex.src/lexer.o: lex.src/lexer.cpp lex.yy.cpp yaccfile.tab.hpp
	$(CXX) $(CXXFLAGS) -c lex.src/lexer.cpp -o lex.src/lexer.o

lex.yy.o: lex.yy.cpp
	$(CXX) $(CXXFLAGS) -c lex.yy.cpp -o lex.yy.o

yaccfile.tab.o: yaccfile.tab.cpp
	$(CXX) $(CXXFLAGS) -c yaccfile.tab.cpp -o yaccfile.tab.o

# Clean up build files
clean:
	rm -f $(TARGET_COMPILER) $(TARGET_LEXER) $(TARGET_PARSER) $(OBJ_COMPILER) $(OBJ_LEXER) $(OBJ_PARSER) lex.yy.cpp yaccfile.tab.cpp yaccfile.tab.hpp

# Run the compiler executable
run_compiler: $(TARGET_COMPILER)
	./$(TARGET_COMPILER)

# Run the lexer executable
run_lexer: $(TARGET_LEXER)
	./$(TARGET_LEXER)

# Run the parser executable
run_parser: $(TARGET_PARSER)
	./$(TARGET_PARSER)
