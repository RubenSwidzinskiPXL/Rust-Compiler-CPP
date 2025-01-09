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

[ \t\r\n]   { 
    if(yytext[0] == '\n') {
        line_nr++;
        col_nr = 1;
    } else {
        update_pos();
    }
}  /* skip all whitespace */

[0-9]+      { 
    update_pos(); 
    yylval.num = atoi(yytext);  // Convert the matched text to integer
    return DEC_LITERAL; 
}

"i32"       { update_pos(); return I32_TYPE; }
"i64"       { update_pos(); return I64_TYPE; }
"u32"       { update_pos(); return U32_TYPE; }
"u64"       { update_pos(); return U64_TYPE; }
"bool"      { update_pos(); return BOOL_TYPE; }

"true"      { update_pos(); return TRUE; }
"false"     { update_pos(); return FALSE; }
"fn"        { update_pos(); return FN; }
"main"      { update_pos(); return MAIN; }
"let"       { update_pos(); return LET; }
"if"        { update_pos(); return IF; }
"else"      { update_pos(); return ELSE; }
"while"     { update_pos(); return WHILE; }
"mut"       { update_pos(); return MUT; }
"return"    { update_pos(); return RETURN; }
"printvar"  { update_pos(); return PRINTVAR; }
"printstring" { update_pos(); return PRINTSTRING; }
"println!"  { update_pos(); return PRINTLN; }

"->"        { update_pos(); return ARROW; }
":"         { update_pos(); return COLON; }
"="         { update_pos(); return EQ; }
"+="        { update_pos(); return PLUSEQ; }
"-="        { update_pos(); return MINUSEQ; }
"+"         { update_pos(); return PLUS; }
"-"         { update_pos(); return MINUS; }
"*"         { update_pos(); return STAR; }
"/"         { update_pos(); return SLASH; }
"&&"        { update_pos(); return ANDAND; }
"||"        { update_pos(); return OROR; }
"!"         { update_pos(); return NOT; }
">"         { update_pos(); return GT; }
">="        { update_pos(); return GE; }
"<"         { update_pos(); return LT; }
"<="        { update_pos(); return LE; }
"=="        { update_pos(); return EQEQ; }
"!="        { update_pos(); return NE; }
"&"         { update_pos(); return AMPERSAND; }
"("         { update_pos(); return LPAREN; }
")"         { update_pos(); return RPAREN; }
"{"         { update_pos(); return LBRACE; }
"}"         { update_pos(); return RBRACE; }
";"         { update_pos(); return SEMICOLON; }
","         { update_pos(); return COMMA; }

[a-zA-Z_][a-zA-Z0-9_]* { 
    update_pos();
    assign_string(yytext);
    return IDENTIFIER;
}

\"[^\"]*\"  { 
    update_pos();
    assign_string(yytext);
    return STRING_LITERAL;
}

"//"[^\n]*  { update_pos(); /* ignore single-line comments */ }
"/*"([^*]|\*+[^*/])*\*+"/" { 
    // For each newline in the comment, call newline()
    for(char *c = yytext; *c; c++) {
        if(*c == '\n') newline();
    }
    update_pos(); /* ignore multi-line comments */
}

%%

int yywrap() {
    return 1;
}
