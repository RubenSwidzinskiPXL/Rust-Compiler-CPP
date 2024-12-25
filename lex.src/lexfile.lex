%{
#include "yaccfile.tab.hpp"
#include <memory>
#include <string>

int line_nr = 1;
int col_nr = 1; 

void update_pos() {
    col_nr += yyleng;
}

void newline() {
    line_nr++;
    col_nr = 1;
}

// Helper function to create string and assign to yylval
void assign_string(const char* text) {
    yylval.str = new std::string(text);
}

%}

%option nounput

%%

[ \t]       { update_pos(); }
[\n]        { newline(); }

[0-9]+      { 
    update_pos(); 
    yylval.num = atoi(yytext);  // Convert the matched text to integer
    return DEC_LITERAL; 
}

"true"      { update_pos(); return TRUE; }
"false"     { update_pos(); return FALSE; }
"fn"        { update_pos(); return FN; }
"let"       { update_pos(); return LET; }
"if"        { update_pos(); return IF; }
"else"      { update_pos(); return ELSE; }
"while"     { update_pos(); return WHILE; }
"mut"       { update_pos(); return MUT; }
"return"    { update_pos(); return RETURN; }
"printvar"  { update_pos(); return PRINTVAR; }
"printstring" { update_pos(); return PRINTSTRING; }

[a-zA-Z_][a-zA-Z0-9_]* { 
    update_pos();
    assign_string(yytext);
    return IDENTIFIER;
}

[a-zA-Z_][a-zA-Z0-9_]*"!" { 
    update_pos();
    assign_string(yytext);
    return MACRO_CALL;
}

\{[a-zA-Z_][a-zA-Z0-9_]*\} {
    update_pos();
    // Strip the braces and store just the variable name
    std::string var(yytext + 1, strlen(yytext) - 2);  // +1 to skip '{', -2 for both braces
    yylval.str = new std::string(var);
    return STRING_LITERAL;
}

\"[^\"]*\"  { 
    update_pos();
    // Strip the quotes
    std::string str(yytext + 1, strlen(yytext) - 2);  // +1 to skip first quote, -2 for both quotes
    yylval.str = new std::string(str);
    return STRING_LITERAL; 
}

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

"//".*      { update_pos(); }  // Single line comments
"/*"([^*]|\*+[^*/])*\*+"/" { 
    for(int i = 0; yytext[i]; i++) {
        if(yytext[i] == '\n') newline();
        else update_pos();
    }
}

.       { 
    fprintf(stderr, "Unexpected character '%s' at line %d, column %d\n", 
            yytext, line_nr, col_nr);
    update_pos();
}

%%

int yywrap() {
    return 1;
}
