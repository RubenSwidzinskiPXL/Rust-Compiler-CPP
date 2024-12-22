#include <iostream>
#include "ast.h"
#include "type_checker.h"
#include "optimizer.h"

extern int yyparse();
extern FILE* yyin;
extern ASTNode* root;


// perhaps this is ever needed again for testing
// int main(int argc, char* argv[]) {
//     if (argc > 1) {
//         FILE* file = fopen(argv[1], "r");
//         if (!file) {
//             std::cerr << "Cannot open file " << argv[1] << std::endl;
//             return 1;
//         }
//         yyin = file;
//     }

//     if (yyparse() != 0) {
//         std::cerr << "Parse error!" << std::endl;
//         return 1;
//     }

//     std::cout << "Parsing successful!" << std::endl;
    
//     if (root) {
//         std::cout << "\nAST Structure:" << std::endl;
//         root->print();
//     }

//     if (yyin != stdin) {
//         fclose(yyin);
//     }

//     return 0;
// } 