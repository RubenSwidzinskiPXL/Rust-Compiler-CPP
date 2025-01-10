#include <iostream>
#include <string>
#include <memory>
#include <cstring>
#include "ast.h"
#include "lexer.h"
#include "type_checker.h"
#include "yaccfile.tab.hpp"
#include "interpreter.h"

extern int yyparse();
extern FILE* yyin;
extern ASTNode* root;
extern char* yytext;
extern int line_nr;
extern int col_nr;
extern YYSTYPE yylval;
extern int yylex_destroy(void);

void cleanup() {
    if (root != nullptr) {
        delete root;
        root = nullptr;
    }
    if (yyin && yyin != stdin) {
        fclose(yyin);
        yyin = nullptr;
    }
    yylex_destroy();
}

void init_parser() {
    memset(&yylval, 0, sizeof(yylval));
}

int main(int argc, char* argv[]) {
    std::unique_ptr<ASTNode> ast_root;

    try {
        init_parser();
        
        if (argc != 2) {
            std::cerr << "Usage: compiler <input_file>\n";
            return 1;
        }

        yyin = fopen(argv[1], "r");
        if (!yyin) {
            std::cerr << "Cannot open file " << argv[1] << std::endl;
            return 1;
        }

        // Parse
        std::cout << "Starting parsing..." << std::endl;
        if (yyparse() != 0) {
            std::cerr << "Parse error at line " << line_nr << ", column " << col_nr << std::endl;
            cleanup();
            return 1;
        }

        // AST ownership
        if (root) {
            ast_root.reset(root);
            root = nullptr;
        } else {
            std::cerr << "Empty AST!" << std::endl;
            cleanup();
            return 1;
        }

        // Type check
        std::cout << "Starting type checking..." << std::endl;
        TypeChecker checker;
        try {
            if (auto stmt = dynamic_cast<const Statement*>(ast_root.get())) {
                checker.check(stmt);
                std::cout << "Type checking passed!" << std::endl;
            } else {
                throw std::runtime_error("Root node is not a Statement");
            }
        } catch (const std::runtime_error& e) {
            std::cerr << "Type error: " << e.what() << std::endl;
            cleanup();
            return 1;
        }

        // Interpreteer
        std::cout << "Starting interpretation..." << std::endl;
        try {
            Interpreter interpreter;
            if (auto block = dynamic_cast<const BlockStatement*>(ast_root.get())) {
                interpreter.interpret(block->getStatements());
            } else {
                std::vector<std::unique_ptr<Statement>> statements;
                statements.push_back(std::unique_ptr<Statement>(
                    dynamic_cast<Statement*>(ast_root.release())
                ));
                interpreter.interpret(statements);
            }
        } catch (const std::runtime_error& e) {
            std::cerr << "Runtime error: " << e.what() << std::endl;
            cleanup();
            return 1;
        }

        cleanup();
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        cleanup();
        return 1;
    }
}