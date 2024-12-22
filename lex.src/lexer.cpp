#include <iostream>
#include <string>
#include "../yaccfile.tab.hpp"
#include "lexer.h"

extern char* yytext;
extern int yylex(void);
extern FILE* yyin;
extern int line_nr;
extern int col_nr;

void printToken(int token) {
    std::cout << "Token: " << token 
              << ", Text: '" << yytext << "'"
              << ", Line: " << line_nr 
              << ", Column: " << col_nr << std::endl;
}


// Perhaps this is ever needed again for testing
// int main(int argc, char* argv[]) {
//     if (argc > 1) {
//         FILE* file = fopen(argv[1], "r");
//         if (!file) {
//             std::cerr << "Cannot open file " << argv[1] << std::endl;
//             return 1;
//         }
//         yyin = file;
//     }

//     int token;
//     while ((token = yylex())) {
//         printToken(token);
//     }
    
//     if (yyin != stdin) {
//         fclose(yyin);
//     }
    
//     return 0;
// }
