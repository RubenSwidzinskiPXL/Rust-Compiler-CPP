%{
#include "yaccfile.tab.hpp"

int line_nr = 1;
int col_nr = 1; 
%}

%%

[0-9]+      { return DEC_LITERAL; }
[a-zA-Z_][a-zA-Z0-9_]* {
    if (strcmp(yytext, "true") == 0) return TRUE;
    if (strcmp(yytext, "false") == 0) return FALSE;
    if (strcmp(yytext, "fn") == 0) return FN;
    if (strcmp(yytext, "let") == 0) return LET;
    if (strcmp(yytext, "if") == 0) return IF;
    if (strcmp(yytext, "else") == 0) return ELSE;
    if (strcmp(yytext, "while") == 0) return WHILE;
    if (strcmp(yytext, "mut") == 0) return MUT;
    if (strcmp(yytext, "printvar") == 0) return PRINTVAR;
    if (strcmp(yytext, "printstring") == 0) return PRINTSTRING;
    return IDENTIFIER;
}

\"([^\\\"]|\\.)*\" { /* Ignore string literals */ }

"("     { return LPAREN; }
")"     { return RPAREN; }
"->"    { return ARROW; }
"{"     { return LBRACE; }
"}"     { return RBRACE; }
";"     { return SEMICOLON; }
":"     { return COLON; }
"="     { return EQ; }
"+"     { return PLUS; }
"-"     { return MINUS; }
"*"     { return STAR; }
"/"     { return SLASH; }
"+="    { return PLUSEQ; }
"-="    { return MINUSEQ; }
"&&"    { return ANDAND; }
"||"    { return OROR; }
"!"     { return NOT; }
">"     { return GT; }
">="    { return GE; }
"<"     { return LT; }
"<="    { return LE; }
"=="    { return EQEQ; }
"!="    { return NE; }
"&"     { return AMPERSAND; }
","     { return COMMA; }

[ \t\n\r]+  { /* Ignore whitespace */ }

.      {
    if (yytext[0] < ' ') {
        fprintf(stderr, "illegal character: ^%c at line %d column %d\n", yytext[0] + '@', line_nr, col_nr);
    } else if (yytext[0] > '~') {
        fprintf(stderr, "illegal character: \\%03o at line %d column %d\n", (int)yytext[0], line_nr, col_nr);
    } else {
        fprintf(stderr, "illegal character: %s at line %d column %d\n", yytext, line_nr, col_nr);
    }
}

%%

int yywrap() {
    return 1;
}