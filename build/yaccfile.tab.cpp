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

// Helper function to convert vector<Statement*> to BlockStatement
Statement* createBlock(std::vector<Statement*>* statements) {
    std::vector<std::unique_ptr<Statement>> smartPtrs;
    for (auto* stmt : *statements) {
        smartPtrs.push_back(std::unique_ptr<Statement>(stmt));
    }
    return new BlockStatement(std::move(smartPtrs));
}

// Helper function to convert unique_ptr vector to shared_ptr vector
std::vector<std::unique_ptr<Statement>> convertStatements(const std::vector<std::unique_ptr<Statement>>& statements) {
    std::vector<std::unique_ptr<Statement>> result;
    for (const auto& stmt : statements) {
        result.push_back(std::unique_ptr<Statement>(stmt->clone()));
    }
    return result;
}

void cleanup_ast() {
    if (root) {
        delete root;
        root = nullptr;
    }
}

#line 109 "build/yaccfile.tab.cpp"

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
  YYSYMBOL_AMPERSAND = 34,                 /* AMPERSAND  */
  YYSYMBOL_IF = 35,                        /* IF  */
  YYSYMBOL_ELSE = 36,                      /* ELSE  */
  YYSYMBOL_WHILE = 37,                     /* WHILE  */
  YYSYMBOL_MUT = 38,                       /* MUT  */
  YYSYMBOL_COMMA = 39,                     /* COMMA  */
  YYSYMBOL_RETURN = 40,                    /* RETURN  */
  YYSYMBOL_MACRO_CALL = 41,                /* MACRO_CALL  */
  YYSYMBOL_STRING_LITERAL = 42,            /* STRING_LITERAL  */
  YYSYMBOL_PRINTLN = 43,                   /* PRINTLN  */
  YYSYMBOL_I32_TYPE = 44,                  /* I32_TYPE  */
  YYSYMBOL_I64_TYPE = 45,                  /* I64_TYPE  */
  YYSYMBOL_U32_TYPE = 46,                  /* U32_TYPE  */
  YYSYMBOL_U64_TYPE = 47,                  /* U64_TYPE  */
  YYSYMBOL_BOOL_TYPE = 48,                 /* BOOL_TYPE  */
  YYSYMBOL_THEN = 49,                      /* THEN  */
  YYSYMBOL_LOWER_THAN_ELSE = 50,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_YYACCEPT = 51,                  /* $accept  */
  YYSYMBOL_program = 52,                   /* program  */
  YYSYMBOL_statement_list = 53,            /* statement_list  */
  YYSYMBOL_statement = 54,                 /* statement  */
  YYSYMBOL_let_statement = 55,             /* let_statement  */
  YYSYMBOL_function_definition = 56,       /* function_definition  */
  YYSYMBOL_parameter_list = 57,            /* parameter_list  */
  YYSYMBOL_type_specifier = 58,            /* type_specifier  */
  YYSYMBOL_block = 59,                     /* block  */
  YYSYMBOL_print_statement = 60,           /* print_statement  */
  YYSYMBOL_if_statement = 61,              /* if_statement  */
  YYSYMBOL_while_statement = 62,           /* while_statement  */
  YYSYMBOL_return_statement = 63,          /* return_statement  */
  YYSYMBOL_expression_statement = 64,      /* expression_statement  */
  YYSYMBOL_expression = 65,                /* expression  */
  YYSYMBOL_binary_operator = 66            /* binary_operator  */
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
typedef yytype_int8 yy_state_t;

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
#define YYFINAL  37
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   342

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  51
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  16
/* YYNRULES -- Number of rules.  */
#define YYNRULES  63
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  122

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   305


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
      45,    46,    47,    48,    49,    50
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   107,   107,   114,   118,   125,   126,   127,   128,   129,
     130,   131,   135,   143,   151,   159,   167,   173,   182,   195,
     216,   230,   249,   258,   269,   270,   271,   272,   273,   274,
     278,   283,   289,   298,   303,   308,   313,   321,   323,   328,
     333,   335,   340,   345,   347,   349,   351,   353,   361,   373,
     385,   397,   398,   399,   400,   401,   402,   403,   404,   405,
     406,   407,   408,   409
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
  "ANDAND", "OROR", "NOT", "GT", "GE", "LT", "LE", "EQEQ", "NE",
  "AMPERSAND", "IF", "ELSE", "WHILE", "MUT", "COMMA", "RETURN",
  "MACRO_CALL", "STRING_LITERAL", "PRINTLN", "I32_TYPE", "I64_TYPE",
  "U32_TYPE", "U64_TYPE", "BOOL_TYPE", "THEN", "LOWER_THAN_ELSE",
  "$accept", "program", "statement_list", "statement", "let_statement",
  "function_definition", "parameter_list", "type_specifier", "block",
  "print_statement", "if_statement", "while_statement", "return_statement",
  "expression_statement", "expression", "binary_operator", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-68)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      94,    35,     4,   -23,   -68,   -68,   -68,    62,     0,    41,
      57,    33,    64,    72,    94,   -68,   -68,   -68,   -68,   -68,
     -68,   -68,   -68,   192,     3,     3,     3,    60,    61,    67,
      38,    75,     3,     3,   -68,   212,    49,   -68,   -68,   -68,
     -68,   -68,   -68,   -68,   -68,   -68,   -68,   -68,   -68,   -68,
     -68,   -68,   -68,     3,   308,   -68,   -68,   -68,   -68,     5,
      -1,     3,    48,   119,   135,   -68,    -7,   308,   -68,    18,
      -6,   -68,   -68,   -68,   -68,   -68,   -68,     2,   232,    -1,
       3,    80,    80,    89,     3,    -1,    20,   -68,    58,   102,
     -68,     3,   -68,    34,   252,    70,   -68,   -68,   151,    80,
     -68,    78,    -1,   -68,   -68,   272,   -68,     3,   -68,    80,
      92,   -68,   -68,   172,    80,   -68,   292,   -68,   -68,   -68,
     -68,   -68
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    46,     0,     0,    43,    44,    45,     0,     0,     0,
       0,     0,     0,     0,     2,     3,     5,     6,     8,     9,
      10,    11,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    41,     0,     0,     1,     4,    42,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,     0,    47,    48,    49,    35,    36,     0,
       0,     0,     0,     0,     0,    40,     0,    50,    22,     0,
       0,    29,    24,    25,    26,    27,    28,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    20,     0,     0,
      12,     0,    16,     0,     0,    37,    39,    34,     0,     0,
      32,     0,     0,    18,    23,     0,    14,     0,    17,     0,
       0,    21,    30,     0,     0,    13,     0,    38,    33,    31,
      19,    15
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -68,   -68,    22,   -13,   -68,   -68,   -68,   -67,   -20,   -68,
     -68,   -68,   -68,   -68,   -11,   -68
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,    13,    14,    15,    16,    17,    70,    77,    87,    18,
      19,    20,    21,    22,    23,    53
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      35,    38,    71,    30,    83,    88,     1,    27,    68,     4,
       5,     6,    93,    54,    55,    56,    69,    90,    99,    28,
      91,    63,    64,     1,     2,     3,     4,     5,     6,     7,
      85,    86,    84,    89,   100,   114,     1,     8,    31,     4,
       5,     6,    67,    72,    73,    74,    75,    76,    34,   106,
      78,    32,   107,    24,    60,     9,    61,    10,    25,    26,
      11,    95,    96,    12,    79,    29,    80,    33,   103,    94,
     102,    86,    37,    98,    36,    57,    58,    59,    62,   111,
     105,     1,     2,     3,     4,     5,     6,     7,    38,   117,
     113,    66,   112,    86,   120,     8,   116,     1,     2,     3,
       4,     5,     6,     7,    97,   104,   109,   118,   101,     0,
       0,     8,     0,     9,     0,    10,     0,     0,    11,     0,
       0,    12,     0,     0,     0,     0,     0,     0,     0,     9,
      81,    10,     0,     0,    11,     0,     0,    12,    40,    41,
      42,    43,     0,     0,    44,    45,    82,    46,    47,    48,
      49,    50,    51,    52,    40,    41,    42,    43,     0,     0,
      44,    45,   110,    46,    47,    48,    49,    50,    51,    52,
      40,    41,    42,    43,     0,     0,    44,    45,     0,    46,
      47,    48,    49,    50,    51,    52,   119,    39,     0,     0,
       0,    40,    41,    42,    43,     0,     0,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    39,     0,     0,
       0,    40,    41,    42,    43,     0,     0,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    65,     0,     0,
       0,    40,    41,    42,    43,     0,     0,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    92,     0,     0,
       0,    40,    41,    42,    43,     0,     0,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,   108,     0,     0,
       0,    40,    41,    42,    43,     0,     0,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,   115,     0,     0,
       0,    40,    41,    42,    43,     0,     0,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,   121,     0,     0,
       0,    40,    41,    42,    43,     0,     0,    44,    45,     0,
      46,    47,    48,    49,    50,    51,    52,    40,    41,    42,
      43,     0,     0,    44,    45,     0,    46,    47,    48,    49,
      50,    51,    52
};

static const yytype_int8 yycheck[] =
{
      11,    14,     3,     3,    11,    11,     3,     3,     3,     6,
       7,     8,    79,    24,    25,    26,    11,    15,    85,    42,
      18,    32,    33,     3,     4,     5,     6,     7,     8,     9,
      12,    13,    39,    39,    14,   102,     3,    17,    38,     6,
       7,     8,    53,    44,    45,    46,    47,    48,    15,    15,
      61,    10,    18,    18,    16,    35,    18,    37,    23,    24,
      40,    81,    82,    43,    16,     3,    18,    10,    88,    80,
      12,    13,     0,    84,    10,    15,    15,    10,     3,    99,
      91,     3,     4,     5,     6,     7,     8,     9,   101,   109,
     101,    42,    14,    13,   114,    17,   107,     3,     4,     5,
       6,     7,     8,     9,    15,     3,    36,    15,    86,    -1,
      -1,    17,    -1,    35,    -1,    37,    -1,    -1,    40,    -1,
      -1,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    35,
      11,    37,    -1,    -1,    40,    -1,    -1,    43,    19,    20,
      21,    22,    -1,    -1,    25,    26,    11,    28,    29,    30,
      31,    32,    33,    34,    19,    20,    21,    22,    -1,    -1,
      25,    26,    11,    28,    29,    30,    31,    32,    33,    34,
      19,    20,    21,    22,    -1,    -1,    25,    26,    -1,    28,
      29,    30,    31,    32,    33,    34,    14,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    -1,    -1,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    -1,    -1,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    -1,    -1,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    -1,    -1,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    -1,    -1,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    -1,    -1,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    15,    -1,    -1,
      -1,    19,    20,    21,    22,    -1,    -1,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    19,    20,    21,
      22,    -1,    -1,    25,    26,    -1,    28,    29,    30,    31,
      32,    33,    34
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,     9,    17,    35,
      37,    40,    43,    52,    53,    54,    55,    56,    60,    61,
      62,    63,    64,    65,    18,    23,    24,     3,    42,     3,
       3,    38,    10,    10,    15,    65,    10,     0,    54,    15,
      19,    20,    21,    22,    25,    26,    28,    29,    30,    31,
      32,    33,    34,    66,    65,    65,    65,    15,    15,    10,
      16,    18,     3,    65,    65,    15,    42,    65,     3,    11,
      57,     3,    44,    45,    46,    47,    48,    58,    65,    16,
      18,    11,    11,    11,    39,    12,    13,    59,    11,    39,
      15,    18,    15,    58,    65,    59,    59,    15,    65,    58,
      14,    53,    12,    59,     3,    65,    15,    18,    15,    36,
      11,    59,    14,    65,    58,    15,    65,    59,    15,    14,
      59,    15
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    51,    52,    53,    53,    54,    54,    54,    54,    54,
      54,    54,    55,    55,    55,    55,    55,    55,    56,    56,
      56,    56,    57,    57,    58,    58,    58,    58,    58,    58,
      59,    59,    59,    60,    60,    60,    60,    61,    61,    62,
      63,    63,    64,    65,    65,    65,    65,    65,    65,    65,
      65,    66,    66,    66,    66,    66,    66,    66,    66,    66,
      66,    66,    66,    66
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     5,     7,     6,     8,     5,     6,     6,     8,
       5,     7,     1,     3,     1,     1,     1,     1,     1,     1,
       3,     4,     2,     7,     5,     3,     3,     5,     7,     5,
       3,     2,     2,     1,     1,     1,     1,     3,     3,     3,
       3,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1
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
  switch (yykind)
    {
    case YYSYMBOL_IDENTIFIER: /* IDENTIFIER  */
#line 95 "yaccfile.grm"
            { delete ((*yyvaluep).str); }
#line 1027 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_STRING_LITERAL: /* STRING_LITERAL  */
#line 95 "yaccfile.grm"
            { delete ((*yyvaluep).str); }
#line 1033 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_statement_list: /* statement_list  */
#line 98 "yaccfile.grm"
            { 
    for (auto* stmt : *((*yyvaluep).stmt_list)) delete stmt;
    delete ((*yyvaluep).stmt_list);
}
#line 1042 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_statement: /* statement  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1048 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_let_statement: /* let_statement  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1054 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_function_definition: /* function_definition  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1060 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_parameter_list: /* parameter_list  */
#line 102 "yaccfile.grm"
            { delete ((*yyvaluep).param_list); }
#line 1066 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_type_specifier: /* type_specifier  */
#line 95 "yaccfile.grm"
            { delete ((*yyvaluep).str); }
#line 1072 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_block: /* block  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1078 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_print_statement: /* print_statement  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1084 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_if_statement: /* if_statement  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1090 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_while_statement: /* while_statement  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1096 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_return_statement: /* return_statement  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1102 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_expression_statement: /* expression_statement  */
#line 97 "yaccfile.grm"
            { delete ((*yyvaluep).stmt); }
#line 1108 "build/yaccfile.tab.cpp"
        break;

    case YYSYMBOL_expression: /* expression  */
#line 96 "yaccfile.grm"
            { delete ((*yyvaluep).expr); }
#line 1114 "build/yaccfile.tab.cpp"
        break;

      default:
        break;
    }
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
#line 107 "yaccfile.grm"
                        { 
        root = createBlock((yyvsp[0].stmt_list)); 
        delete (yyvsp[0].stmt_list);
    }
#line 1387 "build/yaccfile.tab.cpp"
    break;

  case 3: /* statement_list: statement  */
#line 114 "yaccfile.grm"
                       { 
        (yyval.stmt_list) = new std::vector<Statement*>();
        (yyval.stmt_list)->push_back((yyvsp[0].stmt)); 
    }
#line 1396 "build/yaccfile.tab.cpp"
    break;

  case 4: /* statement_list: statement_list statement  */
#line 118 "yaccfile.grm"
                               { 
        (yyvsp[-1].stmt_list)->push_back((yyvsp[0].stmt)); 
        (yyval.stmt_list) = (yyvsp[-1].stmt_list); 
    }
#line 1405 "build/yaccfile.tab.cpp"
    break;

  case 5: /* statement: let_statement  */
#line 125 "yaccfile.grm"
                          { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1411 "build/yaccfile.tab.cpp"
    break;

  case 6: /* statement: function_definition  */
#line 126 "yaccfile.grm"
                          { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1417 "build/yaccfile.tab.cpp"
    break;

  case 7: /* statement: expression_statement  */
#line 127 "yaccfile.grm"
                           { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1423 "build/yaccfile.tab.cpp"
    break;

  case 8: /* statement: print_statement  */
#line 128 "yaccfile.grm"
                          { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1429 "build/yaccfile.tab.cpp"
    break;

  case 9: /* statement: if_statement  */
#line 129 "yaccfile.grm"
                          { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1435 "build/yaccfile.tab.cpp"
    break;

  case 10: /* statement: while_statement  */
#line 130 "yaccfile.grm"
                          { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1441 "build/yaccfile.tab.cpp"
    break;

  case 11: /* statement: return_statement  */
#line 131 "yaccfile.grm"
                          { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1447 "build/yaccfile.tab.cpp"
    break;

  case 12: /* let_statement: LET IDENTIFIER COLON type_specifier SEMICOLON  */
#line 136 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            std::string type(*(yyvsp[-1].str));
            (yyval.stmt) = new LetStatement(name, false, ExprPtr(new TypeSpecifier(type)));
            delete (yyvsp[-3].str);
            delete (yyvsp[-1].str);
        }
#line 1459 "build/yaccfile.tab.cpp"
    break;

  case 13: /* let_statement: LET IDENTIFIER COLON type_specifier EQ expression SEMICOLON  */
#line 144 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-5].str));
            std::string type(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, false, ExprPtr(new TypeSpecifier(type)), ExprPtr((yyvsp[-1].expr)));
            delete (yyvsp[-5].str);
            delete (yyvsp[-3].str);
        }
#line 1471 "build/yaccfile.tab.cpp"
    break;

  case 14: /* let_statement: LET MUT IDENTIFIER COLON type_specifier SEMICOLON  */
#line 152 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            std::string type(*(yyvsp[-1].str));
            (yyval.stmt) = new LetStatement(name, true, ExprPtr(new TypeSpecifier(type)));
            delete (yyvsp[-3].str);
            delete (yyvsp[-1].str);
        }
#line 1483 "build/yaccfile.tab.cpp"
    break;

  case 15: /* let_statement: LET MUT IDENTIFIER COLON type_specifier EQ expression SEMICOLON  */
#line 160 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-5].str));
            std::string type(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, true, ExprPtr(new TypeSpecifier(type)), ExprPtr((yyvsp[-1].expr)));
            delete (yyvsp[-5].str);
            delete (yyvsp[-3].str);
        }
#line 1495 "build/yaccfile.tab.cpp"
    break;

  case 16: /* let_statement: LET IDENTIFIER EQ expression SEMICOLON  */
#line 168 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, false, ExprPtr((yyvsp[-1].expr))); 
            delete (yyvsp[-3].str);
        }
#line 1505 "build/yaccfile.tab.cpp"
    break;

  case 17: /* let_statement: LET MUT IDENTIFIER EQ expression SEMICOLON  */
#line 174 "yaccfile.grm"
        { 
            std::string name(*(yyvsp[-3].str));
            (yyval.stmt) = new LetStatement(name, true, ExprPtr((yyvsp[-1].expr))); 
            delete (yyvsp[-3].str);
        }
#line 1515 "build/yaccfile.tab.cpp"
    break;

  case 18: /* function_definition: FN IDENTIFIER LPAREN parameter_list RPAREN block  */
#line 183 "yaccfile.grm"
        {
            if (auto blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt))) {
                std::vector<std::unique_ptr<Statement>> body;
                for (const auto& stmt : blockStmt->getStatements()) {
                    body.push_back(std::unique_ptr<Statement>(stmt->clone()));
                }
                (yyval.stmt) = new FunctionDefinition(*(yyvsp[-4].str), *(yyvsp[-2].param_list), "void", std::move(body));
            }
            delete (yyvsp[-4].str);
            delete (yyvsp[-2].param_list);
            delete (yyvsp[0].stmt);
        }
#line 1532 "build/yaccfile.tab.cpp"
    break;

  case 19: /* function_definition: FN IDENTIFIER LPAREN parameter_list RPAREN ARROW type_specifier block  */
#line 196 "yaccfile.grm"
        { 
            std::string fname(*(yyvsp[-6].str));
            std::string retType(*(yyvsp[-1].str));
            std::vector<std::string> params;
            if ((yyvsp[-4].param_list)) {
                params = *(yyvsp[-4].param_list);
            }
            BlockStatement* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt));
            std::vector<std::unique_ptr<Statement>> body;
            if (blockStmt) {
                for (const auto& stmt : blockStmt->getStatements()) {
                    body.push_back(std::unique_ptr<Statement>(stmt->clone()));
                }
            }
            (yyval.stmt) = new FunctionDefinition(fname, params, retType, std::move(body));
            delete (yyvsp[-6].str);
            delete (yyvsp[-4].param_list);
            delete (yyvsp[-1].str);
            delete (yyvsp[0].stmt);
        }
#line 1557 "build/yaccfile.tab.cpp"
    break;

  case 20: /* function_definition: FN IDENTIFIER LPAREN RPAREN block  */
#line 217 "yaccfile.grm"
        {
            std::string fname(*(yyvsp[-3].str));
            BlockStatement* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt));
            std::vector<std::unique_ptr<Statement>> body;
            if (blockStmt) {
                for (const auto& stmt : blockStmt->getStatements()) {
                    body.push_back(std::unique_ptr<Statement>(stmt->clone()));
                }
            }
            (yyval.stmt) = new FunctionDefinition(fname, std::vector<std::string>(), "void", std::move(body));
            delete (yyvsp[-3].str);
            delete (yyvsp[0].stmt);
        }
#line 1575 "build/yaccfile.tab.cpp"
    break;

  case 21: /* function_definition: FN IDENTIFIER LPAREN RPAREN ARROW type_specifier block  */
#line 231 "yaccfile.grm"
        {
            std::string fname(*(yyvsp[-5].str));
            std::string retType(*(yyvsp[-1].str));
            BlockStatement* blockStmt = dynamic_cast<BlockStatement*>((yyvsp[0].stmt));
            std::vector<std::unique_ptr<Statement>> body;
            if (blockStmt) {
                for (const auto& stmt : blockStmt->getStatements()) {
                    body.push_back(std::unique_ptr<Statement>(stmt->clone()));
                }
            }
            (yyval.stmt) = new FunctionDefinition(fname, std::vector<std::string>(), retType, std::move(body));
            delete (yyvsp[-5].str);
            delete (yyvsp[-1].str);
            delete (yyvsp[0].stmt);
        }
#line 1595 "build/yaccfile.tab.cpp"
    break;

  case 22: /* parameter_list: IDENTIFIER  */
#line 250 "yaccfile.grm"
        { 
            auto params = new std::vector<std::string>();
            if ((yyvsp[0].str) != nullptr) {
                params->push_back(*(yyvsp[0].str));
                delete (yyvsp[0].str);
            }
            (yyval.param_list) = params;
        }
#line 1608 "build/yaccfile.tab.cpp"
    break;

  case 23: /* parameter_list: parameter_list COMMA IDENTIFIER  */
#line 259 "yaccfile.grm"
        { 
            if ((yyvsp[0].str) != nullptr) {
                (yyvsp[-2].param_list)->push_back(*(yyvsp[0].str));
                delete (yyvsp[0].str);
            }
            (yyval.param_list) = (yyvsp[-2].param_list);
        }
#line 1620 "build/yaccfile.tab.cpp"
    break;

  case 24: /* type_specifier: I32_TYPE  */
#line 269 "yaccfile.grm"
                  { (yyval.str) = new std::string("i32"); }
#line 1626 "build/yaccfile.tab.cpp"
    break;

  case 25: /* type_specifier: I64_TYPE  */
#line 270 "yaccfile.grm"
                  { (yyval.str) = new std::string("i64"); }
#line 1632 "build/yaccfile.tab.cpp"
    break;

  case 26: /* type_specifier: U32_TYPE  */
#line 271 "yaccfile.grm"
                  { (yyval.str) = new std::string("u32"); }
#line 1638 "build/yaccfile.tab.cpp"
    break;

  case 27: /* type_specifier: U64_TYPE  */
#line 272 "yaccfile.grm"
                  { (yyval.str) = new std::string("u64"); }
#line 1644 "build/yaccfile.tab.cpp"
    break;

  case 28: /* type_specifier: BOOL_TYPE  */
#line 273 "yaccfile.grm"
                  { (yyval.str) = new std::string("bool"); }
#line 1650 "build/yaccfile.tab.cpp"
    break;

  case 29: /* type_specifier: IDENTIFIER  */
#line 274 "yaccfile.grm"
                  { (yyval.str) = (yyvsp[0].str); }
#line 1656 "build/yaccfile.tab.cpp"
    break;

  case 30: /* block: LBRACE statement_list RBRACE  */
#line 279 "yaccfile.grm"
        { 
            (yyval.stmt) = createBlock((yyvsp[-1].stmt_list));
            delete (yyvsp[-1].stmt_list);
        }
#line 1665 "build/yaccfile.tab.cpp"
    break;

  case 31: /* block: LBRACE statement_list expression RBRACE  */
#line 284 "yaccfile.grm"
        { 
            (yyvsp[-2].stmt_list)->push_back(new ExpressionStatement(ExprPtr((yyvsp[-1].expr))));
            (yyval.stmt) = createBlock((yyvsp[-2].stmt_list));
            delete (yyvsp[-2].stmt_list);
        }
#line 1675 "build/yaccfile.tab.cpp"
    break;

  case 32: /* block: LBRACE RBRACE  */
#line 290 "yaccfile.grm"
        { 
            auto empty_list = new std::vector<Statement*>();
            (yyval.stmt) = createBlock(empty_list);
            delete empty_list;
        }
#line 1685 "build/yaccfile.tab.cpp"
    break;

  case 33: /* print_statement: PRINTLN LPAREN STRING_LITERAL COMMA expression RPAREN SEMICOLON  */
#line 299 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr((yyvsp[-2].expr)));
            delete (yyvsp[-4].str);
        }
#line 1694 "build/yaccfile.tab.cpp"
    break;

  case 34: /* print_statement: PRINTLN LPAREN STRING_LITERAL RPAREN SEMICOLON  */
#line 304 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr(new StringLiteral(*(yyvsp[-2].str))));
            delete (yyvsp[-2].str);
        }
#line 1703 "build/yaccfile.tab.cpp"
    break;

  case 35: /* print_statement: PRINTVAR IDENTIFIER SEMICOLON  */
#line 309 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr(new Variable(*(yyvsp[-1].str))));
            delete (yyvsp[-1].str);
        }
#line 1712 "build/yaccfile.tab.cpp"
    break;

  case 36: /* print_statement: PRINTSTRING STRING_LITERAL SEMICOLON  */
#line 314 "yaccfile.grm"
        {
            (yyval.stmt) = new PrintStatement(ExprPtr(new StringLiteral(*(yyvsp[-1].str))));
            delete (yyvsp[-1].str);
        }
#line 1721 "build/yaccfile.tab.cpp"
    break;

  case 37: /* if_statement: IF LPAREN expression RPAREN block  */
#line 322 "yaccfile.grm"
        { (yyval.stmt) = new IfStatement(ExprPtr((yyvsp[-2].expr)), StmtPtr((yyvsp[0].stmt)), nullptr); }
#line 1727 "build/yaccfile.tab.cpp"
    break;

  case 38: /* if_statement: IF LPAREN expression RPAREN block ELSE block  */
#line 324 "yaccfile.grm"
        { (yyval.stmt) = new IfStatement(ExprPtr((yyvsp[-4].expr)), StmtPtr((yyvsp[-2].stmt)), StmtPtr((yyvsp[0].stmt))); }
#line 1733 "build/yaccfile.tab.cpp"
    break;

  case 39: /* while_statement: WHILE LPAREN expression RPAREN block  */
#line 329 "yaccfile.grm"
        { (yyval.stmt) = new WhileStatement(ExprPtr((yyvsp[-2].expr)), StmtPtr((yyvsp[0].stmt))); }
#line 1739 "build/yaccfile.tab.cpp"
    break;

  case 40: /* return_statement: RETURN expression SEMICOLON  */
#line 334 "yaccfile.grm"
        { (yyval.stmt) = new ReturnStatement(ExprPtr((yyvsp[-1].expr))); }
#line 1745 "build/yaccfile.tab.cpp"
    break;

  case 41: /* return_statement: RETURN SEMICOLON  */
#line 336 "yaccfile.grm"
        { (yyval.stmt) = new ReturnStatement(nullptr); }
#line 1751 "build/yaccfile.tab.cpp"
    break;

  case 42: /* expression_statement: expression SEMICOLON  */
#line 341 "yaccfile.grm"
        { (yyval.stmt) = new ExpressionStatement(ExprPtr((yyvsp[-1].expr))); }
#line 1757 "build/yaccfile.tab.cpp"
    break;

  case 43: /* expression: DEC_LITERAL  */
#line 346 "yaccfile.grm"
        { (yyval.expr) = new IntegerLiteral((yyvsp[0].num)); }
#line 1763 "build/yaccfile.tab.cpp"
    break;

  case 44: /* expression: TRUE  */
#line 348 "yaccfile.grm"
        { (yyval.expr) = new BooleanLiteral(true); }
#line 1769 "build/yaccfile.tab.cpp"
    break;

  case 45: /* expression: FALSE  */
#line 350 "yaccfile.grm"
        { (yyval.expr) = new BooleanLiteral(false); }
#line 1775 "build/yaccfile.tab.cpp"
    break;

  case 46: /* expression: IDENTIFIER  */
#line 352 "yaccfile.grm"
        { (yyval.expr) = new Variable(*(yyvsp[0].str)); delete (yyvsp[0].str); }
#line 1781 "build/yaccfile.tab.cpp"
    break;

  case 47: /* expression: IDENTIFIER EQ expression  */
#line 354 "yaccfile.grm"
        { 
            (yyval.expr) = new AssignmentExpression(
                ExprPtr(new Variable(*(yyvsp[-2].str))), 
                ExprPtr((yyvsp[0].expr))
            );
            delete (yyvsp[-2].str);
        }
#line 1793 "build/yaccfile.tab.cpp"
    break;

  case 48: /* expression: IDENTIFIER PLUSEQ expression  */
#line 362 "yaccfile.grm"
        { 
            // Create a compound assignment node
            auto target = ExprPtr(new Variable(*(yyvsp[-2].str)));
            auto binop = ExprPtr(new BinaryOperation(
                target->clone(),
                "+=",
                ExprPtr((yyvsp[0].expr))
            ));
            (yyval.expr) = new AssignmentExpression(target, binop);
            delete (yyvsp[-2].str);
        }
#line 1809 "build/yaccfile.tab.cpp"
    break;

  case 49: /* expression: IDENTIFIER MINUSEQ expression  */
#line 374 "yaccfile.grm"
        {
            // Create a compound assignment node
            auto target = ExprPtr(new Variable(*(yyvsp[-2].str)));
            auto binop = ExprPtr(new BinaryOperation(
                target->clone(),
                "-=",
                ExprPtr((yyvsp[0].expr))
            ));
            (yyval.expr) = new AssignmentExpression(target, binop);
            delete (yyvsp[-2].str);
        }
#line 1825 "build/yaccfile.tab.cpp"
    break;

  case 50: /* expression: expression binary_operator expression  */
#line 386 "yaccfile.grm"
        { 
            (yyval.expr) = new BinaryOperation(
                ExprPtr((yyvsp[-2].expr)),
                *(yyvsp[-1].op),
                ExprPtr((yyvsp[0].expr))
            );
            delete (yyvsp[-1].op);
        }
#line 1838 "build/yaccfile.tab.cpp"
    break;

  case 51: /* binary_operator: PLUS  */
#line 397 "yaccfile.grm"
                { (yyval.op) = new std::string("+"); }
#line 1844 "build/yaccfile.tab.cpp"
    break;

  case 52: /* binary_operator: MINUS  */
#line 398 "yaccfile.grm"
                { (yyval.op) = new std::string("-"); }
#line 1850 "build/yaccfile.tab.cpp"
    break;

  case 53: /* binary_operator: STAR  */
#line 399 "yaccfile.grm"
                { (yyval.op) = new std::string("*"); }
#line 1856 "build/yaccfile.tab.cpp"
    break;

  case 54: /* binary_operator: SLASH  */
#line 400 "yaccfile.grm"
                { (yyval.op) = new std::string("/"); }
#line 1862 "build/yaccfile.tab.cpp"
    break;

  case 55: /* binary_operator: ANDAND  */
#line 401 "yaccfile.grm"
                { (yyval.op) = new std::string("&&"); }
#line 1868 "build/yaccfile.tab.cpp"
    break;

  case 56: /* binary_operator: OROR  */
#line 402 "yaccfile.grm"
                { (yyval.op) = new std::string("||"); }
#line 1874 "build/yaccfile.tab.cpp"
    break;

  case 57: /* binary_operator: GT  */
#line 403 "yaccfile.grm"
                { (yyval.op) = new std::string(">"); }
#line 1880 "build/yaccfile.tab.cpp"
    break;

  case 58: /* binary_operator: GE  */
#line 404 "yaccfile.grm"
                { (yyval.op) = new std::string(">="); }
#line 1886 "build/yaccfile.tab.cpp"
    break;

  case 59: /* binary_operator: LT  */
#line 405 "yaccfile.grm"
                { (yyval.op) = new std::string("<"); }
#line 1892 "build/yaccfile.tab.cpp"
    break;

  case 60: /* binary_operator: LE  */
#line 406 "yaccfile.grm"
                { (yyval.op) = new std::string("<="); }
#line 1898 "build/yaccfile.tab.cpp"
    break;

  case 61: /* binary_operator: EQEQ  */
#line 407 "yaccfile.grm"
                { (yyval.op) = new std::string("=="); }
#line 1904 "build/yaccfile.tab.cpp"
    break;

  case 62: /* binary_operator: NE  */
#line 408 "yaccfile.grm"
                { (yyval.op) = new std::string("!="); }
#line 1910 "build/yaccfile.tab.cpp"
    break;

  case 63: /* binary_operator: AMPERSAND  */
#line 409 "yaccfile.grm"
                { (yyval.op) = new std::string("&"); }
#line 1916 "build/yaccfile.tab.cpp"
    break;


#line 1920 "build/yaccfile.tab.cpp"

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

#line 412 "yaccfile.grm"


void yyerror(const char* str) {
    extern int line_nr;    // From lexer
    extern int col_nr;     // From lexer
    std::cerr << "Error: " << str << " at line " << line_nr << ", column " << col_nr << std::endl;
}

class Table {
public:
    struct Symbol {
        std::string type;
        bool is_mutable;
        int value;
    };
    
    std::map<std::string, Symbol> symbolTable;
    
    bool isDeclared(const std::string& name) const {
        return symbolTable.find(name) != symbolTable.end();
    }
    
    bool isMutable(const std::string& name) const {
        auto it = symbolTable.find(name);
        if (it == symbolTable.end()) return false;
        return it->second.is_mutable;
    }
    
    bool checkType(const std::string& name, const std::string& expected_type) const {
        auto it = symbolTable.find(name);
        if (it == symbolTable.end()) return false;
        return it->second.type == expected_type;
    }
};
