/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 8 "yaccfile.grm"

#include <iostream>
#include <string>
#include <map>
#include "lexer.h"
#include "ast.h"
#include <memory>
#include <vector>

void yyerror(const char* str);
ASTNode* root = nullptr;

void cleanup_ast() {
    if (root) {
        delete root;
        root = nullptr;
    }
}

ASTNode* createBlock(std::vector<Statement*>* statements) {
    auto stmts = std::vector<std::unique_ptr<Statement>>();
    for (auto* stmt : *statements) {
        stmts.push_back(std::unique_ptr<Statement>(stmt));
    }
    return new BlockStatement(std::move(stmts));
}

#line 99 "build/yaccfile.tab.cpp"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "yaccfile.tab.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_PRINTVAR = 4,                   /* PRINTVAR  */
  YYSYMBOL_PRINTSTRING = 5,                /* PRINTSTRING  */
  YYSYMBOL_DEC_LITERAL = 6,                /* DEC_LITERAL  */
  YYSYMBOL_TRUE = 7,                       /* TRUE  */
  YYSYMBOL_FALSE = 8,                      /* FALSE  */
  YYSYMBOL_FN = 9,                         /* FN  */
  YYSYMBOL_LPAREN = 10,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 11,                    /* RPAREN  */
  YYSYMBOL_ARROW = 12,                     /* ARROW  */
  YYSYMBOL_LBRACE = 13,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 14,                    /* RBRACE  */
  YYSYMBOL_SEMICOLON = 15,                 /* SEMICOLON  */
  YYSYMBOL_COLON = 16,                     /* COLON  */
  YYSYMBOL_LET = 17,                       /* LET  */
  YYSYMBOL_EQ = 18,                        /* EQ  */
  YYSYMBOL_PLUS = 19,                      /* PLUS  */
  YYSYMBOL_MINUS = 20,                     /* MINUS  */
  YYSYMBOL_STAR = 21,                      /* STAR  */
  YYSYMBOL_SLASH = 22,                     /* SLASH  */
  YYSYMBOL_PLUSEQ = 23,                    /* PLUSEQ  */
  YYSYMBOL_MINUSEQ = 24,                   /* MINUSEQ  */
  YYSYMBOL_ANDAND = 25,                    /* ANDAND  */
  YYSYMBOL_OROR = 26,                      /* OROR  */
  YYSYMBOL_NOT = 27,                       /* NOT  */
  YYSYMBOL_GT = 28,                        /* GT  */
  YYSYMBOL_GE = 29,                        /* GE  */
  YYSYMBOL_LT = 30,                        /* LT  */
  YYSYMBOL_LE = 31,                        /* LE  */
  YYSYMBOL_EQEQ = 32,                      /* EQEQ  */
  YYSYMBOL_NE = 33,                        /* NE  */
  YYSYMBOL_IF = 34,                        /* IF  */
  YYSYMBOL_ELSE = 35,                      /* ELSE  */
  YYSYMBOL_WHILE = 36,                     /* WHILE  */
  YYSYMBOL_MUT = 37,                       /* MUT  */
  YYSYMBOL_COMMA = 38,                     /* COMMA  */
  YYSYMBOL_RETURN = 39,                    /* RETURN  */
  YYSYMBOL_STRING_LITERAL = 40,            /* STRING_LITERAL  */
  YYSYMBOL_PRINTLN = 41,                   /* PRINTLN  */
  YYSYMBOL_I32_TYPE = 42,                  /* I32_TYPE  */
  YYSYMBOL_BOOL_TYPE = 43,                 /* BOOL_TYPE  */
  YYSYMBOL_MAIN = 44,                      /* MAIN  */
  YYSYMBOL_CMP = 45,                       /* CMP  */
  YYSYMBOL_UMINUS = 46,                    /* UMINUS  */
  YYSYMBOL_LOWER_THAN_ELSE = 47,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_EXPR_STMT = 48,                 /* EXPR_STMT  */
  YYSYMBOL_IDENT = 49,                     /* IDENT  */
  YYSYMBOL_LET_BLOCK = 50,                 /* LET_BLOCK  */
  YYSYMBOL_IF_EXPR = 51,                   /* IF_EXPR  */
  YYSYMBOL_FUNC_CALL = 52,                 /* FUNC_CALL  */
  YYSYMBOL_YYACCEPT = 53,                  /* $accept  */
  YYSYMBOL_program = 54,                   /* program  */
  YYSYMBOL_statement_list = 55,            /* statement_list  */
  YYSYMBOL_statement = 56,                 /* statement  */
  YYSYMBOL_let_statement = 57,             /* let_statement  */
  YYSYMBOL_function_definition = 58,       /* function_definition  */
  YYSYMBOL_parameter_list = 59,            /* parameter_list  */
  YYSYMBOL_typed_parameter_list = 60,      /* typed_parameter_list  */
  YYSYMBOL_untyped_parameter_list = 61,    /* untyped_parameter_list  */
  YYSYMBOL_type_specifier = 62,            /* type_specifier  */
  YYSYMBOL_block = 63,                     /* block  */
  YYSYMBOL_block_statement = 64,           /* block_statement  */
  YYSYMBOL_value_block = 65,               /* value_block  */
  YYSYMBOL_block_expression = 66,          /* block_expression  */
  YYSYMBOL_print_statement = 67,           /* print_statement  */
  YYSYMBOL_if_statement = 68,              /* if_statement  */
  YYSYMBOL_if_expression = 69,             /* if_expression  */
  YYSYMBOL_while_statement = 70,           /* while_statement  */
  YYSYMBOL_return_statement = 71,          /* return_statement  */
  YYSYMBOL_expression = 72,                /* expression  */
  YYSYMBOL_logical_expression = 73,        /* logical_expression  */
  YYSYMBOL_comparison_expression = 74,     /* comparison_expression  */
  YYSYMBOL_additive_expression = 75,       /* additive_expression  */
  YYSYMBOL_multiplicative_expression = 76, /* multiplicative_expression  */
  YYSYMBOL_unary_expression = 77,          /* unary_expression  */
  YYSYMBOL_assignment_expression = 78,     /* assignment_expression  */
  YYSYMBOL_postfix_expression = 79,        /* postfix_expression  */
  YYSYMBOL_primary_expression = 80,        /* primary_expression  */
  YYSYMBOL_function_call = 81,             /* function_call  */
  YYSYMBOL_parenthesized_expression = 82,  /* parenthesized_expression  */
  YYSYMBOL_expression_list = 83,           /* expression_list  */
  YYSYMBOL_argument_list = 84              /* argument_list  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  65
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   226

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  53
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  89
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  181

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   307


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   102,   102,   109,   114,   122,   124,   126,   128,   130,
     132,   134,   136,   138,   143,   151,   159,   167,   175,   183,
     189,   198,   209,   221,   231,   242,   255,   256,   260,   268,
     278,   285,   294,   295,   299,   303,   308,   320,   329,   339,
     348,   353,   358,   363,   371,   373,   378,   380,   385,   390,
     392,   397,   398,   399,   403,   404,   406,   411,   412,   414,
     416,   418,   420,   422,   427,   428,   430,   435,   436,   438,
     443,   444,   446,   451,   453,   455,   460,   461,   465,   467,
     469,   471,   473,   474,   478,   491,   496,   501,   510,   511
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER",
  "PRINTVAR", "PRINTSTRING", "DEC_LITERAL", "TRUE", "FALSE", "FN",
  "LPAREN", "RPAREN", "ARROW", "LBRACE", "RBRACE", "SEMICOLON", "COLON",
  "LET", "EQ", "PLUS", "MINUS", "STAR", "SLASH", "PLUSEQ", "MINUSEQ",
  "ANDAND", "OROR", "NOT", "GT", "GE", "LT", "LE", "EQEQ", "NE", "IF",
  "ELSE", "WHILE", "MUT", "COMMA", "RETURN", "STRING_LITERAL", "PRINTLN",
  "I32_TYPE", "BOOL_TYPE", "MAIN", "CMP", "UMINUS", "LOWER_THAN_ELSE",
  "EXPR_STMT", "IDENT", "LET_BLOCK", "IF_EXPR", "FUNC_CALL", "$accept",
  "program", "statement_list", "statement", "let_statement",
  "function_definition", "parameter_list", "typed_parameter_list",
  "untyped_parameter_list", "type_specifier", "block", "block_statement",
  "value_block", "block_expression", "print_statement", "if_statement",
  "if_expression", "while_statement", "return_statement", "expression",
  "logical_expression", "comparison_expression", "additive_expression",
  "multiplicative_expression", "unary_expression", "assignment_expression",
  "postfix_expression", "primary_expression", "function_call",
  "parenthesized_expression", "expression_list", "argument_list", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-119)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     169,     7,    29,   -18,  -119,  -119,  -119,    12,   177,    54,
       9,   192,   192,   177,   177,    94,    34,    39,   169,  -119,
    -119,  -119,  -119,  -119,  -119,  -119,  -119,  -119,  -119,  -119,
      57,    -5,    19,     8,    44,  -119,  -119,  -119,  -119,  -119,
    -119,   177,   177,   177,   177,    61,    88,    60,   107,   169,
     177,    43,  -119,   130,    65,    67,   110,   112,  -119,  -119,
     116,   117,  -119,   126,    92,  -119,  -119,  -119,   192,   192,
     192,   192,   192,   192,   192,   192,   192,   192,   192,   192,
    -119,   108,   134,  -119,  -119,  -119,  -119,  -119,    15,   137,
     169,   136,  -119,  -119,    72,  -119,    56,   177,    78,    54,
     123,   124,    54,  -119,  -119,    -9,    19,    19,     8,     8,
       8,     8,     8,     8,    44,    44,  -119,  -119,   177,  -119,
     145,    93,   151,   125,   127,   117,   177,  -119,  -119,  -119,
       1,   152,    56,   177,   130,    97,   117,   136,   153,   177,
    -119,    56,    56,  -119,   103,   167,   178,  -119,   174,  -119,
     177,  -119,    22,   176,  -119,  -119,  -119,  -119,   181,  -119,
     117,    56,  -119,   185,  -119,   179,   191,  -119,   177,  -119,
     194,  -119,   117,    56,  -119,  -119,   198,  -119,  -119,  -119,
    -119
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    78,     0,     0,    79,    80,    81,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     2,     3,
       7,     8,     6,    34,    53,     9,     5,    83,    10,    11,
      13,    51,    54,    57,    64,    67,    52,    70,    76,    77,
      82,    88,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    35,     0,    13,     0,     0,    78,    72,    71,
       0,     0,    50,     0,     0,     1,     4,    12,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      86,    89,     0,    73,    74,    75,    42,    43,     0,     0,
       0,     0,    85,    36,    13,    39,     0,     0,     0,     0,
      44,    46,     0,    48,    49,     0,    55,    56,    60,    61,
      62,    63,    58,    59,    65,    66,    68,    69,     0,    84,
      30,     0,     0,    26,    27,     0,     0,    38,    32,    33,
       0,     0,     0,     0,     0,    13,     0,     0,     0,     0,
      87,     0,     0,    24,     0,     0,     0,    25,     0,    15,
       0,    19,     0,     0,    37,    45,    47,    41,     0,    28,
       0,     0,    23,     0,    31,     0,     0,    17,     0,    20,
       0,    22,     0,     0,    14,    16,     0,    40,    21,    29,
      18
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -119,  -119,     4,   -15,  -119,  -119,  -119,  -119,  -119,  -118,
     -52,  -119,    70,    64,  -119,  -119,  -119,  -119,  -119,    -8,
    -119,    55,    81,    50,    -1,  -119,  -119,  -119,  -119,  -119,
    -119,  -119
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    17,   134,    19,    20,    21,   122,   123,   124,   130,
      22,    23,   101,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      81,    82
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      51,    54,   138,    66,    18,    60,    61,    63,   100,   103,
      58,    59,    55,    53,   152,    47,   149,    41,   120,   150,
      68,    69,    46,   159,   160,    42,   121,    76,    77,   139,
      43,    44,    45,    80,    83,    84,    85,   167,    66,    65,
     168,    54,    91,   172,    64,    94,    56,    70,    71,    72,
      73,    74,    75,    90,    92,   179,    48,     1,     2,     3,
       4,     5,     6,     7,     8,    78,    79,     9,    52,   143,
      88,    10,    67,   147,    11,    66,    86,   116,   117,    95,
      67,    12,    94,    96,   155,    97,   127,    67,    13,   131,
      14,   135,   162,    15,   132,    16,   133,     1,   128,   129,
       4,     5,     6,    87,     8,   142,   102,    49,   171,    62,
     140,   154,    67,    98,    11,   161,   102,    89,   148,    66,
     178,    12,    41,   106,   107,   153,   114,   115,    50,    99,
     102,   158,   105,     1,     2,     3,     4,     5,     6,     7,
       8,   104,   166,     9,    93,   119,   118,    10,   125,   126,
      11,   108,   109,   110,   111,   112,   113,    12,   136,   137,
     176,   141,   144,   145,    13,   146,    14,   151,   157,    15,
     163,    16,     1,     2,     3,     4,     5,     6,     7,     8,
       1,   164,     9,     4,     5,     6,    10,     8,   154,    11,
      49,   169,   170,     0,   174,    57,    12,    11,     4,     5,
       6,   173,     8,    13,    12,    14,   175,   156,    15,   177,
      16,    50,    11,   180,   165,     0,     0,     0,     0,    12,
       0,     0,     0,     0,     0,     0,    50
};

static const yytype_int16 yycheck[] =
{
       8,     9,    11,    18,     0,    13,    14,    15,    60,    61,
      11,    12,     3,     9,   132,     3,    15,    10,     3,    18,
      25,    26,    40,   141,   142,    18,    11,    19,    20,    38,
      23,    24,     3,    41,    42,    43,    44,    15,    53,     0,
      18,    49,    50,   161,    10,    53,    37,    28,    29,    30,
      31,    32,    33,    49,    11,   173,    44,     3,     4,     5,
       6,     7,     8,     9,    10,    21,    22,    13,    14,   121,
      10,    17,    15,   125,    20,    90,    15,    78,    79,    14,
      15,    27,    90,    16,   136,    18,    14,    15,    34,    97,
      36,    99,   144,    39,    16,    41,    18,     3,    42,    43,
       6,     7,     8,    15,    10,    12,    13,    13,   160,    15,
     118,    14,    15,     3,    20,    12,    13,    10,   126,   134,
     172,    27,    10,    68,    69,   133,    76,    77,    34,    13,
      13,   139,    40,     3,     4,     5,     6,     7,     8,     9,
      10,    15,   150,    13,    14,    11,    38,    17,    11,    13,
      20,    70,    71,    72,    73,    74,    75,    27,    35,    35,
     168,    16,    11,    38,    34,    38,    36,    15,    15,    39,
       3,    41,     3,     4,     5,     6,     7,     8,     9,    10,
       3,     3,    13,     6,     7,     8,    17,    10,    14,    20,
      13,    15,    11,    -1,    15,     3,    27,    20,     6,     7,
       8,    16,    10,    34,    27,    36,    15,   137,    39,    15,
      41,    34,    20,    15,   150,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    34
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,     9,    10,    13,
      17,    20,    27,    34,    36,    39,    41,    54,    55,    56,
      57,    58,    63,    64,    66,    67,    68,    69,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
      82,    10,    18,    23,    24,     3,    40,     3,    44,    13,
      34,    72,    14,    55,    72,     3,    37,     3,    77,    77,
      72,    72,    15,    72,    10,     0,    56,    15,    25,    26,
      28,    29,    30,    31,    32,    33,    19,    20,    21,    22,
      72,    83,    84,    72,    72,    72,    15,    15,    10,    10,
      55,    72,    11,    14,    72,    14,    16,    18,     3,    13,
      63,    65,    13,    63,    15,    40,    74,    74,    75,    75,
      75,    75,    75,    75,    76,    76,    77,    77,    38,    11,
       3,    11,    59,    60,    61,    11,    13,    14,    42,    43,
      62,    72,    16,    18,    55,    72,    35,    35,    11,    38,
      72,    16,    12,    63,    11,    38,    38,    63,    72,    15,
      18,    15,    62,    72,    14,    63,    65,    15,    72,    62,
      62,    12,    63,     3,     3,    66,    72,    15,    18,    15,
      11,    63,    62,    16,    15,    15,    72,    15,    63,    62,
      15
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    53,    54,    55,    55,    56,    56,    56,    56,    56,
      56,    56,    56,    56,    57,    57,    57,    57,    57,    57,
      57,    58,    58,    58,    58,    58,    59,    59,    60,    60,
      61,    61,    62,    62,    63,    64,    64,    65,    66,    66,
      67,    67,    67,    67,    68,    68,    69,    69,    70,    71,
      71,    72,    72,    72,    73,    73,    73,    74,    74,    74,
      74,    74,    74,    74,    75,    75,    75,    76,    76,    76,
      77,    77,    77,    78,    78,    78,    79,    79,    80,    80,
      80,    80,    80,    80,    81,    82,    83,    83,    84,    84
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     2,     1,     7,     5,     7,     6,     8,     5,
       6,     8,     7,     6,     5,     5,     1,     1,     3,     5,
       1,     3,     1,     1,     1,     2,     3,     3,     4,     3,
       7,     5,     3,     3,     3,     5,     3,     5,     3,     3,
       2,     1,     1,     1,     1,     3,     3,     1,     3,     3,
       3,     3,     3,     3,     1,     3,     3,     1,     3,     3,
       1,     2,     2,     3,     3,     3,     1,     1,     1,     1,
       1,     1,     1,     1,     4,     3,     1,     3,     0,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: statement_list  */
#line 102 "yaccfile.grm"
                        { 
        root = createBlock((yyvsp[0].stmt_list)); 
        delete (yyvsp[0].stmt_list);
    }
#line 1307 "build/yaccfile.tab.cpp"
    break;

  case 3: /* statement_list: statement  */
#line 110 "yaccfile.grm"
        {
            (yyval.stmt_list) = new std::vector<Statement*>();
            (yyval.stmt_list)->push_back((yyvsp[0].stmt));
        }
#line 1316 "build/yaccfile.tab.cpp"
    break;

  case 4: /* statement_list: statement_list statement  */
#line 115 "yaccfile.grm"
        {
            (yyvsp[-1].stmt_list)->push_back((yyvsp[0].stmt));
            (yyval.stmt_list) = (yyvsp[-1].stmt_list);
        }
#line 1325 "build/yaccfile.tab.cpp"
    break;

  case 5: /* statement: if_statement  */
#line 123 "yaccfile.grm"
        { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1331 "build/yaccfile.tab.cpp"
    break;

  case 6: /* statement: block  */
#line 125 "yaccfile.grm"
        { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1337 "build/yaccfile.tab.cpp"
    break;

  case 7: /* statement: let_statement  */
#line 127 "yaccfile.grm"
        { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1343 "build/yaccfile.tab.cpp"
    break;

  case 8: /* statement: function_definition  */
#line 129 "yaccfile.grm"
        { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1349 "build/yaccfile.tab.cpp"
    break;

  case 9: /* statement: print_statement  */
#line 131 "yaccfile.grm"
        { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1355 "build/yaccfile.tab.cpp"
    break;

  case 10: /* statement: while_statement  */
#line 133 "yaccfile.grm"
        { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1361 "build/yaccfile.tab.cpp"
    break;

  case 11: /* statement: return_statement  */
#line 135 "yaccfile.grm"
        { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1367 "build/yaccfile.tab.cpp"
    break;

  case 12: /* statement: expression SEMICOLON  */
#line 137 "yaccfile.grm"
        { (yyval.stmt) = new ExpressionStatement(ExprPtr((yyvsp[-1].expr))); }
#line 1373 "build/yaccfile.tab.cpp"
    break;

  case 13: /* statement: expression  */
#line 139 "yaccfile.grm"
        { (yyval.stmt) = new ExpressionStatement(ExprPtr((yyvsp[0].expr))); }
#line 1379 "build/yaccfile.tab.cpp"
    break;

  case 14: /* let_statement: LET IDENTIFIER COLON type_specifier EQ block_expression SEMICOLON  */
#line 144 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-5].str));
            std::string type(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, false, ExprPtr(new TypeSpecifier(type)), ExprPtr((yyvsp[-1].expr)));
            delete (yyvsp[-5].str);
            delete (yyvsp[-3].str);
        }
#line 1391 "build/yaccfile.tab.cpp"
    break;

  case 15: /* let_statement: LET IDENTIFIER COLON type_specifier SEMICOLON  */
#line 152 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            std::string type(*(yyvsp[-1].str));
            (yyval.stmt) = new LetStatement(name, false, ExprPtr(new TypeSpecifier(type)), nullptr);
            delete (yyvsp[-3].str);
            delete (yyvsp[-1].str);
        }
#line 1403 "build/yaccfile.tab.cpp"
    break;

  case 16: /* let_statement: LET IDENTIFIER COLON type_specifier EQ expression SEMICOLON  */
#line 160 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-5].str));
            std::string type(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, false, ExprPtr(new TypeSpecifier(type)), ExprPtr((yyvsp[-1].expr)));
            delete (yyvsp[-5].str);
            delete (yyvsp[-3].str);
        }
#line 1415 "build/yaccfile.tab.cpp"
    break;

  case 17: /* let_statement: LET MUT IDENTIFIER COLON type_specifier SEMICOLON  */
#line 168 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            std::string type(*(yyvsp[-1].str));
            (yyval.stmt) = new LetStatement(name, true, ExprPtr(new TypeSpecifier(type)), nullptr);
            delete (yyvsp[-3].str);
            delete (yyvsp[-1].str);
        }
#line 1427 "build/yaccfile.tab.cpp"
    break;

  case 18: /* let_statement: LET MUT IDENTIFIER COLON type_specifier EQ expression SEMICOLON  */
#line 176 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-5].str));
            std::string type(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, true, ExprPtr(new TypeSpecifier(type)), ExprPtr((yyvsp[-1].expr)));
            delete (yyvsp[-5].str);
            delete (yyvsp[-3].str);
        }
#line 1439 "build/yaccfile.tab.cpp"
    break;

  case 19: /* let_statement: LET IDENTIFIER EQ expression SEMICOLON  */
#line 184 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, false, nullptr, ExprPtr((yyvsp[-1].expr)));
            delete (yyvsp[-3].str);
        }
#line 1449 "build/yaccfile.tab.cpp"
    break;

  case 20: /* let_statement: LET MUT IDENTIFIER EQ expression SEMICOLON  */
#line 190 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, true, nullptr, ExprPtr((yyvsp[-1].expr)));
            delete (yyvsp[-3].str);
        }
#line 1459 "build/yaccfile.tab.cpp"
    break;

  case 21: /* function_definition: FN IDENTIFIER LPAREN parameter_list RPAREN ARROW type_specifier block  */
#line 199 "yaccfile.grm"
        { 
            std::vector<std::unique_ptr<Statement>> body;
            if (auto* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt))) {
                body = blockStmt->moveStatements();
            }
            (yyval.stmt) = new FunctionDefinition(*(yyvsp[-6].str), std::move(*(yyvsp[-4].param_list)), *(yyvsp[-1].str), std::move(body));
            delete (yyvsp[-6].str);
            delete (yyvsp[-1].str);
            delete (yyvsp[0].stmt);
        }
#line 1474 "build/yaccfile.tab.cpp"
    break;

  case 22: /* function_definition: FN IDENTIFIER LPAREN RPAREN ARROW type_specifier block  */
#line 210 "yaccfile.grm"
        { 
            std::vector<std::unique_ptr<Statement>> body;
            if (auto* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt))) {
                body = blockStmt->moveStatements();
            }
            std::vector<std::pair<std::string, std::string>> empty_params;
            (yyval.stmt) = new FunctionDefinition(*(yyvsp[-5].str), std::move(empty_params), *(yyvsp[-1].str), std::move(body));
            delete (yyvsp[-5].str);
            delete (yyvsp[-1].str);
            delete (yyvsp[0].stmt);
        }
#line 1490 "build/yaccfile.tab.cpp"
    break;

  case 23: /* function_definition: FN IDENTIFIER LPAREN parameter_list RPAREN block  */
#line 222 "yaccfile.grm"
        { 
            std::vector<std::unique_ptr<Statement>> body;
            if (auto* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt))) {
                body = blockStmt->moveStatements();
            }
            (yyval.stmt) = new FunctionDefinition(*(yyvsp[-4].str), std::move(*(yyvsp[-2].param_list)), "void", std::move(body));
            delete (yyvsp[-4].str);
            delete (yyvsp[0].stmt);
        }
#line 1504 "build/yaccfile.tab.cpp"
    break;

  case 24: /* function_definition: FN IDENTIFIER LPAREN RPAREN block  */
#line 232 "yaccfile.grm"
        { 
            std::vector<std::unique_ptr<Statement>> body;
            if (auto* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt))) {
                body = blockStmt->moveStatements();
            }
            std::vector<std::pair<std::string, std::string>> empty_params;
            (yyval.stmt) = new FunctionDefinition(*(yyvsp[-3].str), std::move(empty_params), "void", std::move(body));
            delete (yyvsp[-3].str);
            delete (yyvsp[0].stmt);
        }
#line 1519 "build/yaccfile.tab.cpp"
    break;

  case 25: /* function_definition: FN MAIN LPAREN RPAREN block  */
#line 243 "yaccfile.grm"
        { 
            std::vector<std::unique_ptr<Statement>> body;
            if (auto* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt))) {
                body = blockStmt->moveStatements();
            }
            std::vector<std::pair<std::string, std::string>> empty_params;
            (yyval.stmt) = new FunctionDefinition("main", std::move(empty_params), "void", std::move(body));
            delete (yyvsp[0].stmt);
        }
#line 1533 "build/yaccfile.tab.cpp"
    break;

  case 26: /* parameter_list: typed_parameter_list  */
#line 255 "yaccfile.grm"
                            { (yyval.param_list) = (yyvsp[0].param_list); }
#line 1539 "build/yaccfile.tab.cpp"
    break;

  case 27: /* parameter_list: untyped_parameter_list  */
#line 256 "yaccfile.grm"
                             { (yyval.param_list) = (yyvsp[0].param_list); }
#line 1545 "build/yaccfile.tab.cpp"
    break;

  case 28: /* typed_parameter_list: IDENTIFIER COLON type_specifier  */
#line 261 "yaccfile.grm"
        {
            auto params = new std::vector<std::pair<std::string, std::string>>();
            params->push_back(std::make_pair(*(yyvsp[-2].str), *(yyvsp[0].str)));
            delete (yyvsp[-2].str);
            delete (yyvsp[0].str);
            (yyval.param_list) = params;
        }
#line 1557 "build/yaccfile.tab.cpp"
    break;

  case 29: /* typed_parameter_list: typed_parameter_list COMMA IDENTIFIER COLON type_specifier  */
#line 269 "yaccfile.grm"
        {
            (yyvsp[-4].param_list)->push_back(std::make_pair(*(yyvsp[-2].str), *(yyvsp[0].str)));
            delete (yyvsp[-2].str);
            delete (yyvsp[0].str);
            (yyval.param_list) = (yyvsp[-4].param_list);
        }
#line 1568 "build/yaccfile.tab.cpp"
    break;

  case 30: /* untyped_parameter_list: IDENTIFIER  */
#line 279 "yaccfile.grm"
        {
            auto params = new std::vector<std::pair<std::string, std::string>>();
            params->push_back(std::make_pair(*(yyvsp[0].str), "auto"));
            delete (yyvsp[0].str);
            (yyval.param_list) = params;
        }
#line 1579 "build/yaccfile.tab.cpp"
    break;

  case 31: /* untyped_parameter_list: untyped_parameter_list COMMA IDENTIFIER  */
#line 286 "yaccfile.grm"
        {
            (yyvsp[-2].param_list)->push_back(std::make_pair(*(yyvsp[0].str), "auto"));
            delete (yyvsp[0].str);
            (yyval.param_list) = (yyvsp[-2].param_list);
        }
#line 1589 "build/yaccfile.tab.cpp"
    break;

  case 32: /* type_specifier: I32_TYPE  */
#line 294 "yaccfile.grm"
                 { (yyval.str) = new std::string("i32"); }
#line 1595 "build/yaccfile.tab.cpp"
    break;

  case 33: /* type_specifier: BOOL_TYPE  */
#line 295 "yaccfile.grm"
                 { (yyval.str) = new std::string("bool"); }
#line 1601 "build/yaccfile.tab.cpp"
    break;

  case 34: /* block: block_statement  */
#line 299 "yaccfile.grm"
                         { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1607 "build/yaccfile.tab.cpp"
    break;

  case 35: /* block_statement: LBRACE RBRACE  */
#line 304 "yaccfile.grm"
        { 
            auto stmts = std::vector<std::unique_ptr<Statement>>();
            (yyval.stmt) = new BlockStatement(std::move(stmts));
        }
#line 1616 "build/yaccfile.tab.cpp"
    break;

  case 36: /* block_statement: LBRACE statement_list RBRACE  */
#line 309 "yaccfile.grm"
        { 
            auto stmts = std::vector<std::unique_ptr<Statement>>();
            for (auto* stmt : *(yyvsp[-1].stmt_list)) {
                stmts.push_back(std::unique_ptr<Statement>(stmt));
            }
            (yyval.stmt) = new BlockStatement(std::move(stmts));
            delete (yyvsp[-1].stmt_list);
        }
#line 1629 "build/yaccfile.tab.cpp"
    break;

  case 37: /* value_block: LBRACE expression RBRACE  */
#line 321 "yaccfile.grm"
        { 
            auto stmts = std::vector<std::unique_ptr<Statement>>();
            stmts.push_back(std::make_unique<ExpressionStatement>(ExprPtr((yyvsp[-1].expr))));
            (yyval.stmt) = new BlockStatement(std::move(stmts));
        }
#line 1639 "build/yaccfile.tab.cpp"
    break;

  case 38: /* block_expression: LBRACE statement_list expression RBRACE  */
#line 330 "yaccfile.grm"
        { 
            auto stmts = std::vector<std::unique_ptr<Statement>>();
            for (auto* stmt : *(yyvsp[-2].stmt_list)) {
                stmts.push_back(std::unique_ptr<Statement>(stmt));
            }
            stmts.push_back(std::make_unique<ExpressionStatement>(ExprPtr((yyvsp[-1].expr))));
            (yyval.expr) = new ExpressionBlock(std::move(stmts));
            delete (yyvsp[-2].stmt_list);
        }
#line 1653 "build/yaccfile.tab.cpp"
    break;

  case 39: /* block_expression: LBRACE expression RBRACE  */
#line 340 "yaccfile.grm"
        {
            auto stmts = std::vector<std::unique_ptr<Statement>>();
            stmts.push_back(std::make_unique<ExpressionStatement>(ExprPtr((yyvsp[-1].expr))));
            (yyval.expr) = new ExpressionBlock(std::move(stmts));
        }
#line 1663 "build/yaccfile.tab.cpp"
    break;

  case 40: /* print_statement: PRINTLN LPAREN STRING_LITERAL COMMA expression RPAREN SEMICOLON  */
#line 349 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr((yyvsp[-2].expr)));
            delete (yyvsp[-4].str);
        }
#line 1672 "build/yaccfile.tab.cpp"
    break;

  case 41: /* print_statement: PRINTLN LPAREN STRING_LITERAL RPAREN SEMICOLON  */
#line 354 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr(new StringLiteral(*(yyvsp[-2].str))));
            delete (yyvsp[-2].str);
        }
#line 1681 "build/yaccfile.tab.cpp"
    break;

  case 42: /* print_statement: PRINTVAR IDENTIFIER SEMICOLON  */
#line 359 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr(new Variable(*(yyvsp[-1].str))));
            delete (yyvsp[-1].str);
        }
#line 1690 "build/yaccfile.tab.cpp"
    break;

  case 43: /* print_statement: PRINTSTRING STRING_LITERAL SEMICOLON  */
#line 364 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr(new StringLiteral(*(yyvsp[-1].str))));
            delete (yyvsp[-1].str);
        }
#line 1699 "build/yaccfile.tab.cpp"
    break;

  case 44: /* if_statement: IF expression block  */
#line 372 "yaccfile.grm"
        { (yyval.stmt) = new ExpressionStatement(ExprPtr(new IfExpression(ExprPtr((yyvsp[-1].expr)), StmtPtr((yyvsp[0].stmt)), nullptr))); }
#line 1705 "build/yaccfile.tab.cpp"
    break;

  case 45: /* if_statement: IF expression block ELSE block  */
#line 374 "yaccfile.grm"
        { (yyval.stmt) = new ExpressionStatement(ExprPtr(new IfExpression(ExprPtr((yyvsp[-3].expr)), StmtPtr((yyvsp[-2].stmt)), StmtPtr((yyvsp[0].stmt))))); }
#line 1711 "build/yaccfile.tab.cpp"
    break;

  case 46: /* if_expression: IF expression value_block  */
#line 379 "yaccfile.grm"
        { (yyval.expr) = new IfExpression(ExprPtr((yyvsp[-1].expr)), StmtPtr((yyvsp[0].stmt)), nullptr); }
#line 1717 "build/yaccfile.tab.cpp"
    break;

  case 47: /* if_expression: IF expression value_block ELSE value_block  */
#line 381 "yaccfile.grm"
        { (yyval.expr) = new IfExpression(ExprPtr((yyvsp[-3].expr)), StmtPtr((yyvsp[-2].stmt)), StmtPtr((yyvsp[0].stmt))); }
#line 1723 "build/yaccfile.tab.cpp"
    break;

  case 48: /* while_statement: WHILE expression block  */
#line 386 "yaccfile.grm"
        { (yyval.stmt) = new WhileStatement(ExprPtr((yyvsp[-1].expr)), StmtPtr((yyvsp[0].stmt))); }
#line 1729 "build/yaccfile.tab.cpp"
    break;

  case 49: /* return_statement: RETURN expression SEMICOLON  */
#line 391 "yaccfile.grm"
        { (yyval.stmt) = new ReturnStatement(ExprPtr((yyvsp[-1].expr))); }
#line 1735 "build/yaccfile.tab.cpp"
    break;

  case 50: /* return_statement: RETURN SEMICOLON  */
#line 393 "yaccfile.grm"
        { (yyval.stmt) = new ReturnStatement(nullptr); }
#line 1741 "build/yaccfile.tab.cpp"
    break;

  case 55: /* logical_expression: logical_expression ANDAND comparison_expression  */
#line 405 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "&&", ExprPtr((yyvsp[0].expr))); }
#line 1747 "build/yaccfile.tab.cpp"
    break;

  case 56: /* logical_expression: logical_expression OROR comparison_expression  */
#line 407 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "||", ExprPtr((yyvsp[0].expr))); }
#line 1753 "build/yaccfile.tab.cpp"
    break;

  case 58: /* comparison_expression: comparison_expression EQEQ additive_expression  */
#line 413 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "==", ExprPtr((yyvsp[0].expr))); }
#line 1759 "build/yaccfile.tab.cpp"
    break;

  case 59: /* comparison_expression: comparison_expression NE additive_expression  */
#line 415 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "!=", ExprPtr((yyvsp[0].expr))); }
#line 1765 "build/yaccfile.tab.cpp"
    break;

  case 60: /* comparison_expression: comparison_expression GT additive_expression  */
#line 417 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), ">", ExprPtr((yyvsp[0].expr))); }
#line 1771 "build/yaccfile.tab.cpp"
    break;

  case 61: /* comparison_expression: comparison_expression GE additive_expression  */
#line 419 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), ">=", ExprPtr((yyvsp[0].expr))); }
#line 1777 "build/yaccfile.tab.cpp"
    break;

  case 62: /* comparison_expression: comparison_expression LT additive_expression  */
#line 421 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "<", ExprPtr((yyvsp[0].expr))); }
#line 1783 "build/yaccfile.tab.cpp"
    break;

  case 63: /* comparison_expression: comparison_expression LE additive_expression  */
#line 423 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "<=", ExprPtr((yyvsp[0].expr))); }
#line 1789 "build/yaccfile.tab.cpp"
    break;

  case 65: /* additive_expression: additive_expression PLUS multiplicative_expression  */
#line 429 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "+", ExprPtr((yyvsp[0].expr))); }
#line 1795 "build/yaccfile.tab.cpp"
    break;

  case 66: /* additive_expression: additive_expression MINUS multiplicative_expression  */
#line 431 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "-", ExprPtr((yyvsp[0].expr))); }
#line 1801 "build/yaccfile.tab.cpp"
    break;

  case 68: /* multiplicative_expression: multiplicative_expression STAR unary_expression  */
#line 437 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "*", ExprPtr((yyvsp[0].expr))); }
#line 1807 "build/yaccfile.tab.cpp"
    break;

  case 69: /* multiplicative_expression: multiplicative_expression SLASH unary_expression  */
#line 439 "yaccfile.grm"
        { (yyval.expr) = new BinaryOperation(ExprPtr((yyvsp[-2].expr)), "/", ExprPtr((yyvsp[0].expr))); }
#line 1813 "build/yaccfile.tab.cpp"
    break;

  case 71: /* unary_expression: NOT unary_expression  */
#line 445 "yaccfile.grm"
        { (yyval.expr) = new UnaryOperation("!", ExprPtr((yyvsp[0].expr))); }
#line 1819 "build/yaccfile.tab.cpp"
    break;

  case 72: /* unary_expression: MINUS unary_expression  */
#line 447 "yaccfile.grm"
        { (yyval.expr) = new UnaryOperation("-", ExprPtr((yyvsp[0].expr))); }
#line 1825 "build/yaccfile.tab.cpp"
    break;

  case 73: /* assignment_expression: IDENTIFIER EQ expression  */
#line 452 "yaccfile.grm"
        { (yyval.expr) = new AssignmentExpression(ExprPtr(new Variable(*(yyvsp[-2].str))), ExprPtr((yyvsp[0].expr))); delete (yyvsp[-2].str); }
#line 1831 "build/yaccfile.tab.cpp"
    break;

  case 74: /* assignment_expression: IDENTIFIER PLUSEQ expression  */
#line 454 "yaccfile.grm"
        { (yyval.expr) = new CompoundAssignmentExpression(ExprPtr(new Variable(*(yyvsp[-2].str))), "+=", ExprPtr((yyvsp[0].expr))); delete (yyvsp[-2].str); }
#line 1837 "build/yaccfile.tab.cpp"
    break;

  case 75: /* assignment_expression: IDENTIFIER MINUSEQ expression  */
#line 456 "yaccfile.grm"
        { (yyval.expr) = new CompoundAssignmentExpression(ExprPtr(new Variable(*(yyvsp[-2].str))), "-=", ExprPtr((yyvsp[0].expr))); delete (yyvsp[-2].str); }
#line 1843 "build/yaccfile.tab.cpp"
    break;

  case 78: /* primary_expression: IDENTIFIER  */
#line 466 "yaccfile.grm"
        { (yyval.expr) = new Variable(*(yyvsp[0].str)); delete (yyvsp[0].str); }
#line 1849 "build/yaccfile.tab.cpp"
    break;

  case 79: /* primary_expression: DEC_LITERAL  */
#line 468 "yaccfile.grm"
        { (yyval.expr) = new IntegerLiteral((yyvsp[0].num)); }
#line 1855 "build/yaccfile.tab.cpp"
    break;

  case 80: /* primary_expression: TRUE  */
#line 470 "yaccfile.grm"
        { (yyval.expr) = new BooleanLiteral(true); }
#line 1861 "build/yaccfile.tab.cpp"
    break;

  case 81: /* primary_expression: FALSE  */
#line 472 "yaccfile.grm"
        { (yyval.expr) = new BooleanLiteral(false); }
#line 1867 "build/yaccfile.tab.cpp"
    break;

  case 84: /* function_call: IDENTIFIER LPAREN argument_list RPAREN  */
#line 479 "yaccfile.grm"
        { 
            std::vector<ExprPtr> args;
            if ((yyvsp[-1].expr_list)) {
                args = std::move(*(yyvsp[-1].expr_list));
                delete (yyvsp[-1].expr_list);
            }
            (yyval.expr) = new FunctionCall(*(yyvsp[-3].str), std::move(args));
            delete (yyvsp[-3].str);
        }
#line 1881 "build/yaccfile.tab.cpp"
    break;

  case 85: /* parenthesized_expression: LPAREN expression RPAREN  */
#line 492 "yaccfile.grm"
        { (yyval.expr) = (yyvsp[-1].expr); }
#line 1887 "build/yaccfile.tab.cpp"
    break;

  case 86: /* expression_list: expression  */
#line 497 "yaccfile.grm"
        {
            (yyval.expr_list) = new std::vector<ExprPtr>();
            (yyval.expr_list)->push_back(ExprPtr((yyvsp[0].expr)));
        }
#line 1896 "build/yaccfile.tab.cpp"
    break;

  case 87: /* expression_list: expression_list COMMA expression  */
#line 502 "yaccfile.grm"
        {
            (yyvsp[-2].expr_list)->push_back(ExprPtr((yyvsp[0].expr)));
            (yyval.expr_list) = (yyvsp[-2].expr_list);
        }
#line 1905 "build/yaccfile.tab.cpp"
    break;

  case 88: /* argument_list: %empty  */
#line 510 "yaccfile.grm"
        { (yyval.expr_list) = new std::vector<ExprPtr>(); }
#line 1911 "build/yaccfile.tab.cpp"
    break;


#line 1915 "build/yaccfile.tab.cpp"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 514 "yaccfile.grm"


void yyerror(const char* str) {
    extern int line_nr;
    extern int col_nr;
    std::cerr << "Error: " << str << " at line " << line_nr << ", column " << col_nr << std::endl;
}
