#include <iostream>
#include <string>
#include <memory>
#include <cstring>
#include "ast.h"
#include "lexer.h"
#include "type_checker.h"
#include "optimizer.h"
#include "yaccfile.tab.hpp"

extern int yyparse();
extern FILE* yyin;
extern ASTNode* root;
extern char* yytext;
extern int line_nr;
extern int col_nr;
extern YYSTYPE yylval;
extern int yylex_destroy(void);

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

void cleanup() {
    // First clean up lexer resources
    yylex_destroy();

    // Then clean up file resources
    if (yyin && yyin != stdin) {
        fclose(yyin);
        yyin = nullptr;
    }

    // Clean up AST if needed
    if (root != nullptr) {
        delete root;
        root = nullptr;
    }
}

void init_parser() {
    // Initialize yylval to ensure all pointers are null
    memset(&yylval, 0, sizeof(yylval));
}

int main(int argc, char* argv[]) {
    Mode mode = Mode::COMPILE;
    const char* filename = nullptr;
    std::unique_ptr<ASTNode> ast_root;

    try {
        init_parser();
        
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
                    // Clean up string tokens after printing
                    if (yylval.str) {
                        delete yylval.str;
                        yylval.str = nullptr;
                    }
                }
                break;
            }

            case Mode::PARSE: {
                if (yyparse() != 0) {
                    std::cerr << "Parse error at line " << line_nr << ", column " << col_nr << std::endl;
                    cleanup();
                    return 1;
                }
                std::cout << "Parsing successful!" << std::endl;
                
                // Take ownership of the AST root
                if (root) {
                    ast_root.reset(root);
                    root = nullptr; // Prevent double deletion
                    ast_root->print();
                }
                break;
            }

            case Mode::COMPILE: {
                if (yyparse() != 0) {
                    std::cerr << "Parse error at line " << line_nr << ", column " << col_nr << std::endl;
                    cleanup();
                    return 1;
                }

                // Take ownership of the AST root
                if (root) {
                    ast_root.reset(root);
                    root = nullptr; // Prevent double deletion
                } else {
                    std::cerr << "Empty AST!" << std::endl;
                    cleanup();
                    return 1;
                }

                // Type check
                TypeChecker checker;
                try {
                    if (auto stmt = dynamic_cast<const Statement*>(ast_root.get())) {
                        checker.check(stmt);
                        std::cout << "Type checking passed!" << std::endl;
                    } else {
                        throw std::runtime_error("Root node is not a Statement");
                    }
                } catch (const std::runtime_error& e) {
                    std::cerr << "Type error at line " << line_nr << ", column " << col_nr 
                             << ": " << e.what() << std::endl;
                    return 1;
                }

                // Optimize
                Optimizer optimizer;
                try {
                    if (auto stmt = dynamic_cast<const Statement*>(ast_root.get())) {
                        optimizer.optimize(stmt);
                        std::cout << "Optimization complete!" << std::endl;
                    }
                } catch (const std::runtime_error& e) {
                    std::cerr << "Optimization error: " << e.what() << std::endl;
                    return 1;
                }

                // Print final AST
                std::cout << "\nFinal AST:" << std::endl;
                ast_root->print();
                break;
            }
        }

        cleanup();
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        cleanup();
        return 1;
    }
}