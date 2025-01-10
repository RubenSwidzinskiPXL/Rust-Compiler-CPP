/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_BUILD_YACCFILE_TAB_HPP_INCLUDED
# define YY_YY_BUILD_YACCFILE_TAB_HPP_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 1 "yaccfile.grm"

    #include <vector>
    #include <string>
    #include <map>
    #include "ast.h"

#line 56 "build/yaccfile.tab.hpp"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    IDENTIFIER = 258,              /* IDENTIFIER  */
    PRINTVAR = 259,                /* PRINTVAR  */
    PRINTSTRING = 260,             /* PRINTSTRING  */
    DEC_LITERAL = 261,             /* DEC_LITERAL  */
    TRUE = 262,                    /* TRUE  */
    FALSE = 263,                   /* FALSE  */
    FN = 264,                      /* FN  */
    LPAREN = 265,                  /* LPAREN  */
    RPAREN = 266,                  /* RPAREN  */
    ARROW = 267,                   /* ARROW  */
    LBRACE = 268,                  /* LBRACE  */
    RBRACE = 269,                  /* RBRACE  */
    SEMICOLON = 270,               /* SEMICOLON  */
    COLON = 271,                   /* COLON  */
    LET = 272,                     /* LET  */
    EQ = 273,                      /* EQ  */
    PLUS = 274,                    /* PLUS  */
    MINUS = 275,                   /* MINUS  */
    STAR = 276,                    /* STAR  */
    SLASH = 277,                   /* SLASH  */
    PLUSEQ = 278,                  /* PLUSEQ  */
    MINUSEQ = 279,                 /* MINUSEQ  */
    ANDAND = 280,                  /* ANDAND  */
    OROR = 281,                    /* OROR  */
    NOT = 282,                     /* NOT  */
    GT = 283,                      /* GT  */
    GE = 284,                      /* GE  */
    LT = 285,                      /* LT  */
    LE = 286,                      /* LE  */
    EQEQ = 287,                    /* EQEQ  */
    NE = 288,                      /* NE  */
    IF = 289,                      /* IF  */
    ELSE = 290,                    /* ELSE  */
    WHILE = 291,                   /* WHILE  */
    MUT = 292,                     /* MUT  */
    COMMA = 293,                   /* COMMA  */
    RETURN = 294,                  /* RETURN  */
    STRING_LITERAL = 295,          /* STRING_LITERAL  */
    PRINTLN = 296,                 /* PRINTLN  */
    I32_TYPE = 297,                /* I32_TYPE  */
    BOOL_TYPE = 298,               /* BOOL_TYPE  */
    MAIN = 299,                    /* MAIN  */
    CMP = 300,                     /* CMP  */
    UMINUS = 301,                  /* UMINUS  */
    LOWER_THAN_ELSE = 302,         /* LOWER_THAN_ELSE  */
    EXPR_STMT = 303,               /* EXPR_STMT  */
    IDENT = 304,                   /* IDENT  */
    LET_BLOCK = 305,               /* LET_BLOCK  */
    IF_EXPR = 306,                 /* IF_EXPR  */
    FUNC_CALL = 307                /* FUNC_CALL  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 72 "yaccfile.grm"

    std::string* str;
    int num;
    bool boolean;
    Expression* expr;
    Statement* stmt;
    std::vector<Statement*>* stmt_list;
    std::vector<std::pair<std::string, std::string>>* param_list;
    std::vector<ExprPtr>* expr_list;

#line 136 "build/yaccfile.tab.hpp"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_BUILD_YACCFILE_TAB_HPP_INCLUDED  */
