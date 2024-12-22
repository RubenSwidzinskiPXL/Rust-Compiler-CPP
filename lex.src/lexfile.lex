%{
#include "yaccfile.tab.hpp"

int line_nr = 1;
int col_nr = 1; 

void update_pos() {
    col_nr += yyleng;
}

void newline() {
    line_nr++;
    col_nr = 1;
}
%}

%option nounput

%%

[ \t]       { update_pos(); }
[\n]        { newline(); }

[0-9]+      { update_pos(); return DEC_LITERAL; }
[a-zA-Z_][a-zA-Z0-9_]* {
    update_pos();
    if (strcmp(yytext, "true") == 0) return TRUE;
    if (strcmp(yytext, "false") == 0) return FALSE;
    if (strcmp(yytext, "fn") == 0) return FN;
    if (strcmp(yytext, "let") == 0) return LET;
    if (strcmp(yytext, "if") == 0) return IF;
    if (strcmp(yytext, "else") == 0) return ELSE;
    if (strcmp(yytext, "while") == 0) return WHILE;
    if (strcmp(yytext, "mut") == 0) return MUT;
    if (strcmp(yytext, "return") == 0) return RETURN;
    if (strcmp(yytext, "printvar") == 0) return PRINTVAR;
    if (strcmp(yytext, "printstring") == 0) return PRINTSTRING;
    yylval.str = new std::string(yytext);
    return IDENTIFIER;
}

\"([^\\\"]|\\.)*\" { update_pos(); return PRINTSTRING; }

"("     { update_pos(); return LPAREN; }
")"     { update_pos(); return RPAREN; }
"->"    { update_pos(); return ARROW; }
"{"     { update_pos(); return LBRACE; }
"}"     { update_pos(); return RBRACE; }
";"     { update_pos(); return SEMICOLON; }
":"     { update_pos(); return COLON; }
"="     { update_pos(); return EQ; }
"+"     { update_pos(); return PLUS; }
"-"     { update_pos(); return MINUS; }
"*"     { update_pos(); return STAR; }
"/"     { update_pos(); return SLASH; }
"+="    { update_pos(); return PLUSEQ; }
"-="    { update_pos(); return MINUSEQ; }
"&&"    { update_pos(); return ANDAND; }
"||"    { update_pos(); return OROR; }
"!"     { update_pos(); return NOT; }
">"     { update_pos(); return GT; }
">="    { update_pos(); return GE; }
"<"     { update_pos(); return LT; }
"<="    { update_pos(); return LE; }
"=="    { update_pos(); return EQEQ; }
"!="    { update_pos(); return NE; }
"&"     { update_pos(); return AMPERSAND; }
","     { update_pos(); return COMMA; }

.       { 
    fprintf(stderr, "Unexpected character '%s' at line %d, column %d\n", 
            yytext, line_nr, col_nr);
    update_pos();
}

%%

int yywrap() {
    return 1;
}
