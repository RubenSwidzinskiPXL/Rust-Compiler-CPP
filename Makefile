# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I. -Ilex.src
LDFLAGS = 

# Tools
FLEX = flex
BISON = bison

# Source directories
LEX_DIR = lex.src
PARSER_DIR = .

# Output executables
LEXER = lexer
PARSER = parser
COMPILER = compiler

# Source files
COMMON_SOURCES = compiler_utils.cpp ast.cpp type_checker.cpp optimizer.cpp
GENERATED_SOURCES = lex.yy.cpp yaccfile.tab.cpp
LEXER_SOURCES = $(LEX_DIR)/lexer.cpp
PARSER_SOURCES = parser.cpp
COMPILER_SOURCES = compiler_main.cpp

# Object files
COMMON_OBJECTS = $(COMMON_SOURCES:.cpp=.o)
GENERATED_OBJECTS = $(GENERATED_SOURCES:.cpp=.o)
LEXER_OBJECTS = $(LEXER_SOURCES:.cpp=.o)
PARSER_OBJECTS = $(PARSER_SOURCES:.cpp=.o)
COMPILER_OBJECTS = $(COMPILER_SOURCES:.cpp=.o)

# All targets
all: $(LEXER) $(PARSER) $(COMPILER)

# Generate lexer
lex.yy.cpp: $(LEX_DIR)/lexfile.lex yaccfile.tab.hpp
	$(FLEX) -o $@ $<

# Generate parser
yaccfile.tab.cpp yaccfile.tab.hpp: yaccfile.grm
	$(BISON) -d -v -o yaccfile.tab.cpp $<

# Build lexer executable
$(LEXER): $(LEXER_OBJECTS) $(GENERATED_OBJECTS) $(COMMON_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Build parser executable
$(PARSER): $(PARSER_OBJECTS) $(GENERATED_OBJECTS) $(COMMON_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Build compiler executable
$(COMPILER): $(COMPILER_OBJECTS) $(GENERATED_OBJECTS) $(COMMON_OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Generic rule for object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Dependencies
$(LEXER_OBJECTS) $(PARSER_OBJECTS) $(COMPILER_OBJECTS): yaccfile.tab.hpp

# Clean
clean:
	rm -f $(LEXER) $(PARSER) $(COMPILER)
	rm -f *.o $(LEX_DIR)/*.o
	rm -f lex.yy.cpp yaccfile.tab.cpp yaccfile.tab.hpp yaccfile.output
	rm -f *~ $(LEX_DIR)/*~

.PHONY: all clean