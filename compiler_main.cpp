#include <iostream>
#include <string>
#include "ast.h"
#include "type_checker.h"
#include "optimizer.h"
#include "lexer.h"
#include <memory>

extern int yyparse();
extern FILE* yyin;
extern std::unique_ptr<ASTNode> root;
extern char* yytext;
extern int line_nr;
extern int col_nr;

void printToken(int token) {
    std::cout << "Token: " << token 
              << ", Text: '" << yytext << "'"
              << ", Line: " << line_nr 
              << ", Column: " << col_nr << std::endl;
}

void printUsage() {
    std::cout << "Usage: compiler [mode] [input_file]\n"
              << "Modes:\n"
              << "  --lex     : Run lexical analysis only\n"
              << "  --parse   : Run parsing only\n"
              << "  --compile : Run full compilation (default)\n";
}

enum class Mode {
    LEX,
    PARSE,
    COMPILE
};

int main(int argc, char* argv[]) {
    Mode mode = Mode::COMPILE;
    const char* filename = nullptr;

    // Parse command line arguments
    if (argc < 2) {
        printUsage();
        return 1;
    }

    std::string arg1(argv[1]);
    if (arg1 == "--lex") {
        mode = Mode::LEX;
        filename = argc > 2 ? argv[2] : nullptr;
    } else if (arg1 == "--parse") {
        mode = Mode::PARSE;
        filename = argc > 2 ? argv[2] : nullptr;
    } else if (arg1 == "--compile") {
        mode = Mode::COMPILE;
        filename = argc > 2 ? argv[2] : nullptr;
    } else {
        filename = argv[1];
    }

    // Open input file if specified
    if (filename) {
        yyin = fopen(filename, "r");
        if (!yyin) {
            std::cerr << "Cannot open file " << filename << std::endl;
            return 1;
        }
    }

    // Execute requested mode
    switch (mode) {
        case Mode::LEX: {
            int token;
            while ((token = yylex())) {
                printToken(token);
            }
            break;
        }

        case Mode::PARSE: {
            if (yyparse() != 0) {
                std::cerr << "Parse error!" << std::endl;
                return 1;
            }
            std::cout << "Parsing successful!" << std::endl;
            if (root) {
                std::cout << "\nAST Structure:" << std::endl;
                root->print();
            }
            break;
        }

        case Mode::COMPILE: {
            // Parse
            if (yyparse() != 0) {
                std::cerr << "Parse error!" << std::endl;
                return 1;
            }

            if (!root) {
                std::cerr << "Empty AST!" << std::endl;
                return 1;
            }

            // Type check
            TypeChecker checker;
            try {
                checker.check(dynamic_cast<const Statement*>(root.get()));
                std::cout << "Type checking passed!" << std::endl;
            } catch (const std::runtime_error& e) {
                std::cerr << "Type error: " << e.what() << std::endl;
                return 1;
            }

            // Optimize
            Optimizer optimizer;
            if (auto stmt = dynamic_cast<const Statement*>(root.get())) {
                try {
                    optimizer.optimize(stmt);
                    std::cout << "Optimization complete!" << std::endl;
                } catch (const std::runtime_error& e) {
                    std::cerr << "Optimization error: " << e.what() << std::endl;
                    return 1;
                }
            }

            // Print final AST
            std::cout << "\nFinal AST:" << std::endl;
            root->print();
            break;
        }
    }

    if (yyin && yyin != stdin) {
        fclose(yyin);
    }

    return 0;
}