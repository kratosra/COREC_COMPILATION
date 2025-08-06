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
#line 1 "src/corec.y"

/* --- Zone C : inclusions, prototypes, variables globales --- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"
#include "treesyn.h"
#include "dependency.h"
#include "mips.h"

void yyerror(const char *s);
int yylex(void);

extern int lineno;
extern char *yytext;
AccessibleVarList accessiblevarlist[MAX_FUNCS];
/* Table des symboles */
SymbolTable *symtab = NULL;

/* Racine de l'AST */
ast *root_ast = NULL;

/* Variables globales pour gérer le scope et les attributs */
int scope_global = 0;      /* éventuellement pas forcément utilisé */
int current_scope = 0;     /* scope courant (celui de la fonction en cours) */
int functionCount = 0;     /* compteur pour donner scope=1,2,... aux fonctions */

int flag_in = 0;
int flag_out = 0;
int flag_inout = 0;
int flag_loc = 0;

#line 104 "src/corec.tab.c"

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

#include "corec.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_PROG = 3,                       /* PROG  */
  YYSYMBOL_DEF = 4,                        /* DEF  */
  YYSYMBOL_MAIN = 5,                       /* MAIN  */
  YYSYMBOL_LOC_TOK = 6,                    /* LOC_TOK  */
  YYSYMBOL_DOM_TOK = 7,                    /* DOM_TOK  */
  YYSYMBOL_REC_TOK = 8,                    /* REC_TOK  */
  YYSYMBOL_IN_TOK = 9,                     /* IN_TOK  */
  YYSYMBOL_IN = 10,                        /* IN  */
  YYSYMBOL_OUT_TOK = 11,                   /* OUT_TOK  */
  YYSYMBOL_INOUT_TOK = 12,                 /* INOUT_TOK  */
  YYSYMBOL_READ = 13,                      /* READ  */
  YYSYMBOL_PRINT = 14,                     /* PRINT  */
  YYSYMBOL_PRINTSTR = 15,                  /* PRINTSTR  */
  YYSYMBOL_ID = 16,                        /* ID  */
  YYSYMBOL_ENTIER = 17,                    /* ENTIER  */
  YYSYMBOL_FLOTTANT = 18,                  /* FLOTTANT  */
  YYSYMBOL_CHAINE = 19,                    /* CHAINE  */
  YYSYMBOL_PLUS = 20,                      /* PLUS  */
  YYSYMBOL_MOINS = 21,                     /* MOINS  */
  YYSYMBOL_MUL = 22,                       /* MUL  */
  YYSYMBOL_DIV = 23,                       /* DIV  */
  YYSYMBOL_MOD = 24,                       /* MOD  */
  YYSYMBOL_EQ = 25,                        /* EQ  */
  YYSYMBOL_PLUSEQ = 26,                    /* PLUSEQ  */
  YYSYMBOL_MINUSEQ = 27,                   /* MINUSEQ  */
  YYSYMBOL_MULEQ = 28,                     /* MULEQ  */
  YYSYMBOL_DIVEQ = 29,                     /* DIVEQ  */
  YYSYMBOL_LT = 30,                        /* LT  */
  YYSYMBOL_GT = 31,                        /* GT  */
  YYSYMBOL_LE = 32,                        /* LE  */
  YYSYMBOL_GE = 33,                        /* GE  */
  YYSYMBOL_DBL_EQ = 34,                    /* DBL_EQ  */
  YYSYMBOL_ACCO = 35,                      /* ACCO  */
  YYSYMBOL_ACCF = 36,                      /* ACCF  */
  YYSYMBOL_PARO = 37,                      /* PARO  */
  YYSYMBOL_PARF = 38,                      /* PARF  */
  YYSYMBOL_CROO = 39,                      /* CROO  */
  YYSYMBOL_CROF = 40,                      /* CROF  */
  YYSYMBOL_PV = 41,                        /* PV  */
  YYSYMBOL_VIRG = 42,                      /* VIRG  */
  YYSYMBOL_COLON = 43,                     /* COLON  */
  YYSYMBOL_DOTDOT = 44,                    /* DOTDOT  */
  YYSYMBOL_QMARK = 45,                     /* QMARK  */
  YYSYMBOL_PCT = 46,                       /* PCT  */
  YYSYMBOL_YYACCEPT = 47,                  /* $accept  */
  YYSYMBOL_PROG_RULE = 48,                 /* PROG_RULE  */
  YYSYMBOL_LFONC = 49,                     /* LFONC  */
  YYSYMBOL_FONC = 50,                      /* FONC  */
  YYSYMBOL_LOC = 51,                       /* LOC  */
  YYSYMBOL_LDECL = 52,                     /* LDECL  */
  YYSYMBOL_DECL = 53,                      /* DECL  */
  YYSYMBOL_ARRAY = 54,                     /* ARRAY  */
  YYSYMBOL_DLIST = 55,                     /* DLIST  */
  YYSYMBOL_ARGS = 56,                      /* ARGS  */
  YYSYMBOL_LARGS = 57,                     /* LARGS  */
  YYSYMBOL_SECTIONARGS = 58,               /* SECTIONARGS  */
  YYSYMBOL_ARGLIST = 59,                   /* ARGLIST  */
  YYSYMBOL_ELTARG = 60,                    /* ELTARG  */
  YYSYMBOL_DOM = 61,                       /* DOM  */
  YYSYMBOL_DOMLIST = 62,                   /* DOMLIST  */
  YYSYMBOL_D = 63,                         /* D  */
  YYSYMBOL_REC = 64,                       /* REC  */
  YYSYMBOL_BLOCKINST = 65,                 /* BLOCKINST  */
  YYSYMBOL_LISTEI = 66,                    /* LISTEI  */
  YYSYMBOL_I = 67,                         /* I  */
  YYSYMBOL_AOP = 68,                       /* AOP  */
  YYSYMBOL_COND = 69,                      /* COND  */
  YYSYMBOL_B = 70,                         /* B  */
  YYSYMBOL_OPREL = 71,                     /* OPREL  */
  YYSYMBOL_CALL = 72,                      /* CALL  */
  YYSYMBOL_LCALL = 73,                     /* LCALL  */
  YYSYMBOL_PRECINST = 74,                  /* PRECINST  */
  YYSYMBOL_ARRAYREF = 75,                  /* ARRAYREF  */
  YYSYMBOL_ELIST = 76,                     /* ELIST  */
  YYSYMBOL_E = 77,                         /* E  */
  YYSYMBOL_T = 78,                         /* T  */
  YYSYMBOL_F = 79                          /* F  */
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
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   182

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  47
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  33
/* YYNRULES -- Number of rules.  */
#define YYNRULES  84
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  161

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   301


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
      45,    46
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   119,   119,   138,   145,   153,   194,   202,   208,   216,
     222,   232,   242,   253,   262,   279,   285,   295,   302,   311,
     317,   324,   331,   338,   349,   355,   365,   374,   387,   393,
     399,   406,   412,   422,   433,   443,   449,   459,   465,   475,
     480,   487,   494,   499,   504,   509,   515,   521,   530,   535,
     540,   545,   550,   559,   572,   578,   586,   591,   596,   601,
     606,   615,   621,   630,   636,   642,   648,   658,   669,   679,
     685,   695,   702,   709,   715,   724,   731,   738,   745,   754,
     759,   764,   769,   774,   781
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
  "\"end of file\"", "error", "\"invalid token\"", "PROG", "DEF", "MAIN",
  "LOC_TOK", "DOM_TOK", "REC_TOK", "IN_TOK", "IN", "OUT_TOK", "INOUT_TOK",
  "READ", "PRINT", "PRINTSTR", "ID", "ENTIER", "FLOTTANT", "CHAINE",
  "PLUS", "MOINS", "MUL", "DIV", "MOD", "EQ", "PLUSEQ", "MINUSEQ", "MULEQ",
  "DIVEQ", "LT", "GT", "LE", "GE", "DBL_EQ", "ACCO", "ACCF", "PARO",
  "PARF", "CROO", "CROF", "PV", "VIRG", "COLON", "DOTDOT", "QMARK", "PCT",
  "$accept", "PROG_RULE", "LFONC", "FONC", "LOC", "LDECL", "DECL", "ARRAY",
  "DLIST", "ARGS", "LARGS", "SECTIONARGS", "ARGLIST", "ELTARG", "DOM",
  "DOMLIST", "D", "REC", "BLOCKINST", "LISTEI", "I", "AOP", "COND", "B",
  "OPREL", "CALL", "LCALL", "PRECINST", "ARRAYREF", "ELIST", "E", "T", "F", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-88)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-43)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      20,    17,    14,     2,   -88,   -88,    60,    45,   -88,    43,
      63,   106,    98,    10,    79,    -5,   106,   122,   132,   107,
     -88,   -88,   134,   143,    11,    11,    11,   -88,   -88,    79,
      -1,   110,    10,   144,   111,   -88,    42,   119,   -88,   -88,
     114,   -88,   114,   114,    99,   143,    12,   -88,   -88,    -1,
      -1,   -88,   -88,   121,   108,   -88,    -1,   -88,   120,   134,
     123,   124,   125,    66,    53,   -88,   -88,   -88,    46,   100,
      76,   127,    11,   -88,   102,   128,    -8,    -1,   -88,    64,
      28,    28,    28,    28,    28,    38,   121,    -1,   -88,   141,
      -7,   139,   -88,   -88,   -88,   -88,   -88,    -1,    47,   -88,
      -1,   -88,   -88,   -88,   -88,   -88,    -1,   -88,   -88,   -88,
     -88,   129,   -88,   148,   -88,    80,   -88,    96,   121,   -88,
     108,   108,   -88,   -88,   -88,   -88,    -1,   -10,   130,    83,
     131,   133,   135,   121,   -88,    53,   121,    -2,   -88,   -88,
      -4,   -88,    -1,   121,    -1,   -88,   -88,   -88,   -88,   -88,
     -88,    42,   -88,   -88,   121,     1,   -88,   136,   -88,    42,
     -88
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     1,     4,     0,     0,     3,     0,
       0,     8,     0,     7,    30,     0,     8,    11,     0,     6,
      10,    13,    29,     0,     0,     0,     0,    18,    20,    30,
       0,     0,     0,     0,    28,    32,     0,     0,    27,    26,
      21,    25,    22,    23,     0,     0,    80,    83,    84,     0,
       0,    81,    82,    12,    74,    78,     0,     9,     0,     0,
       0,     0,     0,    80,     0,    34,    36,    39,    81,    82,
       0,     0,     0,    17,     0,     0,     0,     0,    73,     0,
       0,     0,     0,     0,     0,     0,    16,     0,    31,     0,
       0,     0,    48,    49,    50,    51,    52,     0,     0,    38,
       0,    56,    57,    58,    59,    60,     0,     2,    24,    19,
       5,     0,    62,     0,    65,     0,    66,     0,    70,    79,
      71,    72,    75,    76,    77,    14,     0,     0,     0,     0,
       0,     0,     0,    40,    35,     0,    41,     0,    67,    61,
       0,    68,     0,    15,     0,    43,    44,    45,    46,    47,
      37,    55,    63,    64,    69,     0,    54,     0,    33,    55,
      53
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -88,   -88,   -88,   -88,   151,   -88,   138,     0,   -88,   -88,
     -88,   101,   118,   104,   145,   -88,   113,   137,   142,   -88,
     -62,   112,   -88,    18,   -88,   -36,   -88,   -87,   -35,   -88,
     -25,    65,    51
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,     6,     8,    14,    19,    20,    39,    85,    16,
      44,    28,    40,    41,    23,    34,    35,    37,   156,    98,
      66,    97,    67,   157,   106,    51,   115,   116,    52,   117,
      70,    54,    55
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      68,    69,    99,   131,    24,    53,    25,    26,   111,   129,
      80,    81,   111,    21,     4,    46,    47,    48,    80,    81,
      49,    80,    81,     1,    78,    79,    17,    38,    68,    69,
     112,    86,    21,     3,   144,    27,    50,     5,   113,   113,
     114,   158,   113,   151,    46,    47,    48,    18,    18,    76,
       9,    77,   118,   153,   130,    60,    61,    62,    63,    47,
      48,    10,   127,    49,     7,    50,    60,    61,    62,    63,
      47,    48,   133,   150,    49,   136,   125,    64,    11,    50,
     126,   137,   -42,   134,    80,    81,    22,   -42,   135,   -42,
      50,    92,    93,    94,    95,    96,    80,    81,    12,    68,
      69,   143,   119,    76,   152,    77,   101,   102,   103,   104,
     105,    24,    13,    25,    26,    68,    69,   154,   139,   155,
      76,   146,   140,    68,    69,    92,    93,    94,    95,    96,
      82,    83,    84,   122,   123,   124,   141,    15,   142,    73,
      74,    80,    81,    42,    43,   120,   121,    30,    31,    32,
      33,    36,    56,    59,    58,    71,    72,   128,   132,    87,
      89,    90,    91,   107,   110,   138,    76,    29,   145,   147,
      57,   148,    88,   149,    45,   109,   108,   160,    65,   159,
       0,   100,    75
};

static const yytype_int16 yycheck[] =
{
      36,    36,    64,    90,     9,    30,    11,    12,    16,    16,
      20,    21,    16,    13,     0,    16,    17,    18,    20,    21,
      21,    20,    21,     3,    49,    50,    16,    16,    64,    64,
      38,    56,    32,    16,    44,    40,    37,    35,    46,    46,
      76,    40,    46,    45,    16,    17,    18,    37,    37,    37,
       5,    39,    77,   140,    90,    13,    14,    15,    16,    17,
      18,    16,    87,    21,     4,    37,    13,    14,    15,    16,
      17,    18,    97,   135,    21,   100,    38,    35,    35,    37,
      42,   106,    36,    36,    20,    21,     7,    41,    41,    43,
      37,    25,    26,    27,    28,    29,    20,    21,    35,   135,
     135,   126,    38,    37,   140,    39,    30,    31,    32,    33,
      34,     9,     6,    11,    12,   151,   151,   142,    38,   144,
      37,    38,    42,   159,   159,    25,    26,    27,    28,    29,
      22,    23,    24,    82,    83,    84,    40,    39,    42,    40,
      41,    20,    21,    25,    26,    80,    81,    25,    16,    42,
      16,     8,    42,    42,    10,    36,    42,    16,    19,    39,
      37,    37,    37,    36,    36,    17,    37,    16,    38,    38,
      32,    38,    59,    38,    29,    74,    72,   159,    36,    43,
      -1,    69,    45
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    48,    16,     0,    35,    49,     4,    50,     5,
      16,    35,    35,     6,    51,    39,    56,    16,    37,    52,
      53,    54,     7,    61,     9,    11,    12,    40,    58,    51,
      25,    16,    42,    16,    62,    63,     8,    64,    16,    54,
      59,    60,    59,    59,    57,    61,    16,    17,    18,    21,
      37,    72,    75,    77,    78,    79,    42,    53,    10,    42,
      13,    14,    15,    16,    35,    65,    67,    69,    72,    75,
      77,    36,    42,    40,    41,    64,    37,    39,    77,    77,
      20,    21,    22,    23,    24,    55,    77,    39,    63,    37,
      37,    37,    25,    26,    27,    28,    29,    68,    66,    67,
      68,    30,    31,    32,    33,    34,    71,    36,    60,    58,
      36,    16,    38,    46,    72,    73,    74,    76,    77,    38,
      78,    78,    79,    79,    79,    38,    42,    77,    16,    16,
      72,    74,    19,    77,    36,    41,    77,    77,    17,    38,
      42,    40,    42,    77,    44,    38,    38,    38,    38,    38,
      67,    45,    72,    74,    77,    77,    65,    70,    40,    43,
      70
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    47,    48,    49,    49,    50,    51,    51,    51,    52,
      52,    53,    53,    53,    54,    55,    55,    56,    56,    57,
      57,    58,    58,    58,    59,    59,    60,    60,    61,    61,
      61,    62,    62,    63,    64,    65,    65,    66,    66,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    68,    68,
      68,    68,    68,    69,    70,    70,    71,    71,    71,    71,
      71,    72,    72,    73,    73,    73,    73,    74,    75,    76,
      76,    77,    77,    77,    77,    78,    78,    78,    78,    79,
      79,    79,    79,    79,    79
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,    12,     2,     0,     8,     2,     1,     0,     3,
       1,     1,     3,     1,     5,     3,     1,     4,     2,     3,
       0,     2,     2,     2,     3,     1,     1,     1,     2,     1,
       0,     3,     1,     7,     2,     3,     1,     3,     1,     1,
       3,     3,     1,     4,     4,     4,     4,     4,     1,     1,
       1,     1,     1,     7,     1,     0,     1,     1,     1,     1,
       1,     4,     3,     3,     3,     1,     1,     2,     4,     3,
       1,     3,     3,     2,     1,     3,     3,     3,     1,     3,
       1,     1,     1,     1,     1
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
  case 2: /* PROG_RULE: PROG ID ACCO LFONC DEF MAIN ACCO LOC DOM REC ACCF ACCF  */
#line 120 "src/corec.y"
    { 

      root_ast = ast_new_node("PROGRAM", (yyvsp[-10].str));
      add_child(root_ast, (yyvsp[-8].node));           /* LFONC */
      (yyvsp[-6].node)=ast_new_node("MAIN", "Main");
      add_child((yyvsp[-6].node), (yyvsp[-4].node)); /* ARGS */
      add_child((yyvsp[-6].node), (yyvsp[-3].node)); /* LOC */
      add_child((yyvsp[-6].node), (yyvsp[-2].node)); /* DOM */
     
      add_child(root_ast, (yyvsp[-6].node));
      
      printf("Programme '%s' reconnu.\n", (yyvsp[-10].str));
      insertSymbol(symtab, "Main", SYMBOL_FUNC, "void", scope_global, "");
    }
#line 1296 "src/corec.tab.c"
    break;

  case 3: /* LFONC: LFONC FONC  */
#line 139 "src/corec.y"
    {
      printf("[DEBUG] Nouvelle fonction ajoutée.\n");
      add_child((yyvsp[-1].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-1].node);
    }
#line 1306 "src/corec.tab.c"
    break;

  case 4: /* LFONC: %empty  */
#line 145 "src/corec.y"
    {
      printf("[DEBUG] Fin de la liste de fonctions.\n");
      (yyval.node) = ast_new_node("FUNCTIONS", NULL);
    }
#line 1315 "src/corec.tab.c"
    break;

  case 5: /* FONC: DEF ID ACCO ARGS LOC DOM REC ACCF  */
#line 154 "src/corec.y"
    {
      functionCount++;
      current_scope = functionCount;
      printf("[DEBUG] Fonction '%s' reconnue à la ligne %d, scope = %d.\n", (yyvsp[-6].str), lineno, current_scope);
      
      insertSymbol(symtab, (yyvsp[-6].str), SYMBOL_FUNC, "void", current_scope, "");
      
      (yyval.node) = ast_new_node("FUNCTION", (yyvsp[-6].str));
      add_child((yyval.node), (yyvsp[-4].node)); /* ARGS */
      add_child((yyval.node), (yyvsp[-3].node)); /* LOC */
      add_child((yyval.node), (yyvsp[-2].node)); /* DOM */
      add_child((yyval.node), (yyvsp[-1].node)); /* REC */
      
      /* 
         Initialisation de la liste des variables accessibles pour la fonction en cours.
         accessiblevarlist[current_scope] est une structure contenant :
           - un tableau de variables accessibles (accessiblevarlist[current_scope].vars)
           - un compteur (accessiblevarlist[current_scope].count)
      */
      accessiblevarlist[current_scope].count = current_scope;
      
      /* On remplit la liste à partir des trois sections :
         - ARGS : on extrait les variables et leur mode d'accès (in, out, inout)
         - LOC : variables locales
         - DOM : variables définissant le domaine (par exemple dans une déclaration "D")
         
         La fonction add_type_to_vars() doit parcourir l'AST fourni (dont le type est ici "SECTIONARGS", "DECL_LIST", etc.)
         et appeler register_accessible_var() pour chaque variable trouvée.
      */
      add_type_to_vars((yyvsp[-4].node), accessiblevarlist[current_scope].vars, &accessiblevarlist[current_scope].count);
      add_type_to_vars((yyvsp[-3].node), accessiblevarlist[current_scope].vars, &accessiblevarlist[current_scope].count);
      add_type_to_vars((yyvsp[-2].node), accessiblevarlist[current_scope].vars, &accessiblevarlist[current_scope].count);
      
      /* Optionnel : affichage pour débogage de la liste des variables accessibles pour la fonction */
      print_registered_vars(accessiblevarlist[current_scope].vars, accessiblevarlist[current_scope].count, (yyvsp[-6].str));
    }
#line 1356 "src/corec.tab.c"
    break;

  case 6: /* LOC: LOC_TOK LDECL  */
#line 195 "src/corec.y"
    {
      flag_loc = 1;
      (yyval.node) = ast_new_node("LOC", NULL);
      add_child((yyval.node), (yyvsp[0].node));
     
      printf("[DEBUG] Déclarations locales reconnues.\n");
    }
#line 1368 "src/corec.tab.c"
    break;

  case 7: /* LOC: LOC_TOK  */
#line 203 "src/corec.y"
    {
      printf("[DEBUG] Section 'Loc:' vide reconnue.\n");
      (yyval.node) = ast_new_node("LOC", NULL);
    }
#line 1377 "src/corec.tab.c"
    break;

  case 8: /* LOC: %empty  */
#line 208 "src/corec.y"
    {
      printf("[DEBUG] Section 'Loc:' absente.\n");
      (yyval.node) = ast_new_node("LOC", NULL);
    }
#line 1386 "src/corec.tab.c"
    break;

  case 9: /* LDECL: LDECL VIRG DECL  */
#line 217 "src/corec.y"
    {
      printf("[DEBUG] Nouvelle déclaration ajoutée.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1396 "src/corec.tab.c"
    break;

  case 10: /* LDECL: DECL  */
#line 223 "src/corec.y"
    {
      printf("[DEBUG] Déclaration reconnue.\n");
      (yyval.node) = ast_new_node("DECL_LIST", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1406 "src/corec.tab.c"
    break;

  case 11: /* DECL: ID  */
#line 233 "src/corec.y"
    { 
      printf("[DEBUG] Déclaration de l'identifiant '%s'.\n", (yyvsp[0].str));
      (yyval.node) = ast_new_node("VAR_DECL", (yyvsp[0].str));
      {
        char attr[10] = "";
        if(flag_loc) strcpy(attr, "Loc");
        insertSymbol(symtab, (yyvsp[0].str), SYMBOL_VAR, "int", current_scope, attr);
      }
    }
#line 1420 "src/corec.tab.c"
    break;

  case 12: /* DECL: ID EQ E  */
#line 243 "src/corec.y"
    {
      //printf("[DEBUG] Affectation reconnue : %s = ...\n", $1);
      //$$ = ast_new_node("ASSIGN", $1);
      //add_child($$, $3);
      //insertSymbol(symtab, $1, SYMBOL_VAR, "int", current_scope, "");
       printf("[DEBUG] Affectation reconnue : %s = ...\n", (yyvsp[-2].str));
      (yyval.node) = ast_new_node("VAR_DECL", (yyvsp[-2].str));
      add_child((yyval.node),(yyvsp[0].node));
      insertSymbol(symtab, (yyvsp[-2].str), SYMBOL_VAR, "int", current_scope, "");
    }
#line 1435 "src/corec.tab.c"
    break;

  case 13: /* DECL: ARRAY  */
#line 254 "src/corec.y"
    {
      printf("[DEBUG] Tableau déclaré.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 1444 "src/corec.tab.c"
    break;

  case 14: /* ARRAY: PARO ID VIRG DLIST PARF  */
#line 263 "src/corec.y"
    {
      printf("[DEBUG] Tableau '%s' déclaré avec liste de dimensions.\n", (yyvsp[-3].str));
      (yyval.node) = ast_new_node("ARRAY_DECL", (yyvsp[-3].str));
      /* Parcours du nœud DLIST pour ajouter chaque dimension individuellement comme enfant du nœud ARRAY_DECL */
      for (int i = 0; i < (yyvsp[-1].node)->nb_children; i++) {
      printf("-----------------------------------------------------------------");
          add_child((yyval.node), (yyvsp[-1].node)->children[i]);
          
          printf("this is children %s\n", (yyvsp[-1].node)->children[i]->val);
      }
      display_ast((yyval.node), (yyvsp[-1].node)->nb_children);
    }
#line 1461 "src/corec.tab.c"
    break;

  case 15: /* DLIST: DLIST VIRG E  */
#line 280 "src/corec.y"
    {
      printf("[DEBUG] Dimension ajoutée à la liste.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1471 "src/corec.tab.c"
    break;

  case 16: /* DLIST: E  */
#line 286 "src/corec.y"
    {
      printf("[DEBUG] Dimension reconnue.\n");
      (yyval.node) = ast_new_node("DLIST", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1481 "src/corec.tab.c"
    break;

  case 17: /* ARGS: CROO SECTIONARGS LARGS CROF  */
#line 296 "src/corec.y"
    { 
      printf("[DEBUG] Arguments de fonction reconnus.\n");
      (yyval.node) = ast_new_node("ARGS", NULL);
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[-1].node));
    }
#line 1492 "src/corec.tab.c"
    break;

  case 18: /* ARGS: CROO CROF  */
#line 303 "src/corec.y"
    {
      printf("[DEBUG] Arguments de fonction vides reconnus.\n");
      (yyval.node) = ast_new_node("ARGS", NULL);
    }
#line 1501 "src/corec.tab.c"
    break;

  case 19: /* LARGS: LARGS PV SECTIONARGS  */
#line 312 "src/corec.y"
    {
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1510 "src/corec.tab.c"
    break;

  case 20: /* LARGS: %empty  */
#line 317 "src/corec.y"
    {
      (yyval.node) = ast_new_node("LARGS", NULL);
    }
#line 1518 "src/corec.tab.c"
    break;

  case 21: /* SECTIONARGS: IN_TOK ARGLIST  */
#line 325 "src/corec.y"
    { 
      flag_in = 0;
      printf("[DEBUG] Arguments 'in:' reconnus.\n");
      (yyval.node) = ast_new_node("SECTIONARGS", "in");
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1529 "src/corec.tab.c"
    break;

  case 22: /* SECTIONARGS: OUT_TOK ARGLIST  */
#line 332 "src/corec.y"
    { 
      flag_out = 0;
      printf("[DEBUG] Arguments 'out:' reconnus.\n");
      (yyval.node) = ast_new_node("SECTIONARGS", "out");
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1540 "src/corec.tab.c"
    break;

  case 23: /* SECTIONARGS: INOUT_TOK ARGLIST  */
#line 339 "src/corec.y"
    { 
      flag_inout = 0;
      printf("[DEBUG] Arguments 'inout:' reconnus.\n");
      (yyval.node) = ast_new_node("SECTIONARGS", "inout");
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1551 "src/corec.tab.c"
    break;

  case 24: /* ARGLIST: ARGLIST VIRG ELTARG  */
#line 350 "src/corec.y"
    {
      printf("[DEBUG] Nouvel argument ajouté à la liste.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1561 "src/corec.tab.c"
    break;

  case 25: /* ARGLIST: ELTARG  */
#line 356 "src/corec.y"
    {
      printf("[DEBUG] Argument reconnu.\n");
      (yyval.node) = ast_new_node("ARGLIST", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1571 "src/corec.tab.c"
    break;

  case 26: /* ELTARG: ARRAY  */
#line 366 "src/corec.y"
    {
      char attr[10] = "";
      if(flag_in) strcpy(attr, "in");
      else if(flag_out) strcpy(attr, "out");
      else if(flag_inout) strcpy(attr, "inout");
      insertSymbol(symtab, (yyvsp[0].node)->val, SYMBOL_VAR, "array", current_scope, attr);
      (yyval.node) = (yyvsp[0].node);
    }
#line 1584 "src/corec.tab.c"
    break;

  case 27: /* ELTARG: ID  */
#line 375 "src/corec.y"
    {
      char attr[10] = "";
      if(flag_in) strcpy(attr, "in");
      else if(flag_out) strcpy(attr, "out");
      else if(flag_inout) strcpy(attr, "inout");
      insertSymbol(symtab, (yyvsp[0].str), SYMBOL_VAR, "int", current_scope, attr);
      (yyval.node) = ast_new_node("ID_ARG", (yyvsp[0].str));
    }
#line 1597 "src/corec.tab.c"
    break;

  case 28: /* DOM: DOM_TOK DOMLIST  */
#line 388 "src/corec.y"
    {
      printf("[DEBUG] Section 'Dom:' reconnue.\n");
      (yyval.node) = ast_new_node("DOM", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1607 "src/corec.tab.c"
    break;

  case 29: /* DOM: DOM_TOK  */
#line 394 "src/corec.y"
    {
      printf("[DEBUG] Section 'Dom:' vide reconnue.\n");
      (yyval.node) = ast_new_node("DOM", NULL);
    }
#line 1616 "src/corec.tab.c"
    break;

  case 30: /* DOM: %empty  */
#line 399 "src/corec.y"
    {
      (yyval.node) = ast_new_node("DOM", NULL);
    }
#line 1624 "src/corec.tab.c"
    break;

  case 31: /* DOMLIST: DOMLIST VIRG D  */
#line 407 "src/corec.y"
    {
      printf("[DEBUG] Nouvel domaine ajouté à la liste.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1634 "src/corec.tab.c"
    break;

  case 32: /* DOMLIST: D  */
#line 413 "src/corec.y"
    {
      printf("[DEBUG] Domaine reconnu.\n");
      (yyval.node) = ast_new_node("DOMLIST", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1644 "src/corec.tab.c"
    break;

  case 33: /* D: ID IN CROO E DOTDOT E CROF  */
#line 423 "src/corec.y"
    {
      printf("[DEBUG] Domaine : %s in [..] reconnu.\n", (yyvsp[-6].str));
      (yyval.node) = ast_new_node("DOMAIN", (yyvsp[-6].str));
      add_child((yyval.node), (yyvsp[-3].node)); /* borne inférieure */
      add_child((yyval.node), (yyvsp[-1].node)); /* borne supérieure */
    }
#line 1655 "src/corec.tab.c"
    break;

  case 34: /* REC: REC_TOK BLOCKINST  */
#line 434 "src/corec.y"
    {
      printf("[DEBUG] Section 'Rec:' reconnue.\n");
      (yyval.node) = ast_new_node("REC", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1665 "src/corec.tab.c"
    break;

  case 35: /* BLOCKINST: ACCO LISTEI ACCF  */
#line 444 "src/corec.y"
    {
      printf("[DEBUG] Bloc d'instructions reconnu.\n");
      (yyval.node) = ast_new_node("BLOCKINST", NULL);
      add_child((yyval.node), (yyvsp[-1].node));
    }
#line 1675 "src/corec.tab.c"
    break;

  case 36: /* BLOCKINST: I  */
#line 450 "src/corec.y"
    {
      printf("[DEBUG] Instruction unique reconnue.\n");
      (yyval.node) = ast_new_node("BLOCKINST", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1685 "src/corec.tab.c"
    break;

  case 37: /* LISTEI: LISTEI PV I  */
#line 460 "src/corec.y"
    {
      printf("[DEBUG] Nouvelle instruction ajoutée dans la liste d'instructions.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1695 "src/corec.tab.c"
    break;

  case 38: /* LISTEI: I  */
#line 466 "src/corec.y"
    {
      printf("[DEBUG] Instruction reconnue.\n");
      (yyval.node) = ast_new_node("LISTEI", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1705 "src/corec.tab.c"
    break;

  case 39: /* I: COND  */
#line 476 "src/corec.y"
    {
      printf("[DEBUG] Condition reconnue.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 1714 "src/corec.tab.c"
    break;

  case 40: /* I: ID AOP E  */
#line 481 "src/corec.y"
    {
      printf("[DEBUG] Affectation reconnue : %s (opération).\n", (yyvsp[-2].str));
      (yyval.node) = ast_new_node("ASSIGN", (yyvsp[-2].str));
      add_child((yyval.node),(yyvsp[-1].node));
      add_child((yyvsp[-1].node), (yyvsp[0].node));
    }
#line 1725 "src/corec.tab.c"
    break;

  case 41: /* I: ARRAYREF AOP E  */
#line 488 "src/corec.y"
    {
      printf("[DEBUG] Affectation à un tableau reconnue.\n");
      (yyval.node) = ast_new_node("ARRAY_ASSIGN", NULL);
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1736 "src/corec.tab.c"
    break;

  case 42: /* I: CALL  */
#line 495 "src/corec.y"
    {
      printf("[DEBUG] Appel de fonction reconnu.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 1745 "src/corec.tab.c"
    break;

  case 43: /* I: READ PARO ID PARF  */
#line 500 "src/corec.y"
    {
      printf("[DEBUG] Lecture avec 'read' de la variable '%s'.\n", (yyvsp[-1].str));
      (yyval.node) = ast_new_node("READ", (yyvsp[-1].str));
    }
#line 1754 "src/corec.tab.c"
    break;

  case 44: /* I: PRINT PARO ID PARF  */
#line 505 "src/corec.y"
    {
      printf("[DEBUG] Impression de la variable '%s'.\n", (yyvsp[-1].str));
      (yyval.node) = ast_new_node("PRINT", (yyvsp[-1].str));
    }
#line 1763 "src/corec.tab.c"
    break;

  case 45: /* I: PRINT PARO CALL PARF  */
#line 510 "src/corec.y"
    {
      printf("[DEBUG] Impression du résultat d'un appel de fonction.\n");
      (yyval.node) = ast_new_node("PRINT", NULL);
      add_child((yyval.node), (yyvsp[-1].node));
    }
#line 1773 "src/corec.tab.c"
    break;

  case 46: /* I: PRINT PARO PRECINST PARF  */
#line 516 "src/corec.y"
    {
      printf("[DEBUG] Impression d'une référence relative.\n");
      (yyval.node) = ast_new_node("PRINT", NULL);
      add_child((yyval.node), (yyvsp[-1].node));
    }
#line 1783 "src/corec.tab.c"
    break;

  case 47: /* I: PRINTSTR PARO CHAINE PARF  */
#line 522 "src/corec.y"
    {
      printf("[DEBUG] Impression de la chaîne de caractères : %s.\n", (yyvsp[-1].str));
      (yyval.node) = ast_new_node("PRINTSTR", (yyvsp[-1].str));
    }
#line 1792 "src/corec.tab.c"
    break;

  case 48: /* AOP: EQ  */
#line 531 "src/corec.y"
    {
      printf("[DEBUG] Opérateur d'affectation : '='.\n");
      (yyval.node) = ast_new_node("OP_EQ", "=");
    }
#line 1801 "src/corec.tab.c"
    break;

  case 49: /* AOP: PLUSEQ  */
#line 536 "src/corec.y"
    {
      printf("[DEBUG] Opérateur d'affectation : '+='.\n");
      (yyval.node) = ast_new_node("OP_PLUSEQ", "+=");
    }
#line 1810 "src/corec.tab.c"
    break;

  case 50: /* AOP: MINUSEQ  */
#line 541 "src/corec.y"
    {
      printf("[DEBUG] Opérateur d'affectation : '-='.\n");
      (yyval.node) = ast_new_node("OP_MINUSEQ", "-=");
    }
#line 1819 "src/corec.tab.c"
    break;

  case 51: /* AOP: MULEQ  */
#line 546 "src/corec.y"
    {
      printf("[DEBUG] Opérateur d'affectation : '*='.\n");
      (yyval.node) = ast_new_node("OP_MULEQ", "*=");
    }
#line 1828 "src/corec.tab.c"
    break;

  case 52: /* AOP: DIVEQ  */
#line 551 "src/corec.y"
    {
      printf("[DEBUG] Opérateur d'affectation : '/='.\n");
      (yyval.node) = ast_new_node("OP_DIVEQ", "/=");
    }
#line 1837 "src/corec.tab.c"
    break;

  case 53: /* COND: E OPREL E QMARK B COLON B  */
#line 560 "src/corec.y"
    {
      printf("[DEBUG] Condition reconnue avec opérateur relationnel.\n");
      (yyval.node) = ast_new_node("COND", NULL);
      add_child((yyval.node), (yyvsp[-6].node));
      add_child((yyval.node), (yyvsp[-4].node));
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1850 "src/corec.tab.c"
    break;

  case 54: /* B: BLOCKINST  */
#line 573 "src/corec.y"
    {
      printf("[DEBUG] Bloc d'instructions reconnu comme partie de la condition.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 1859 "src/corec.tab.c"
    break;

  case 55: /* B: %empty  */
#line 578 "src/corec.y"
    {
      printf("[DEBUG] Partie optionnelle d'une condition (vide) reconnue.\n");
      (yyval.node) = ast_new_node("B", NULL);
    }
#line 1868 "src/corec.tab.c"
    break;

  case 56: /* OPREL: LT  */
#line 587 "src/corec.y"
    {
      printf("[DEBUG] Opérateur relationnel : '<'.\n");
      (yyval.node) = ast_new_node("OP", "<");
    }
#line 1877 "src/corec.tab.c"
    break;

  case 57: /* OPREL: GT  */
#line 592 "src/corec.y"
    {
      printf("[DEBUG] Opérateur relationnel : '>'.\n");
      (yyval.node) = ast_new_node("OP", ">");
    }
#line 1886 "src/corec.tab.c"
    break;

  case 58: /* OPREL: LE  */
#line 597 "src/corec.y"
    {
      printf("[DEBUG] Opérateur relationnel : '<='.\n");
      (yyval.node) = ast_new_node("OP", "<=");
    }
#line 1895 "src/corec.tab.c"
    break;

  case 59: /* OPREL: GE  */
#line 602 "src/corec.y"
    {
      printf("[DEBUG] Opérateur relationnel : '>='.\n");
      (yyval.node) = ast_new_node("OP", ">=");
    }
#line 1904 "src/corec.tab.c"
    break;

  case 60: /* OPREL: DBL_EQ  */
#line 607 "src/corec.y"
    {
      printf("[DEBUG] Opérateur relationnel : '=='.\n");
      (yyval.node) = ast_new_node("OP", "==");
    }
#line 1913 "src/corec.tab.c"
    break;

  case 61: /* CALL: ID PARO LCALL PARF  */
#line 616 "src/corec.y"
    {
      printf("[DEBUG] Appel de fonction '%s' avec arguments.\n", (yyvsp[-3].str));
      (yyval.node) = ast_new_node("CALL", (yyvsp[-3].str));
      add_child((yyval.node), (yyvsp[-1].node));
    }
#line 1923 "src/corec.tab.c"
    break;

  case 62: /* CALL: ID PARO PARF  */
#line 622 "src/corec.y"
    {
      printf("[DEBUG] Appel de fonction '%s' sans arguments.\n", (yyvsp[-2].str));
      (yyval.node) = ast_new_node("CALL", (yyvsp[-2].str));
    }
#line 1932 "src/corec.tab.c"
    break;

  case 63: /* LCALL: LCALL VIRG CALL  */
#line 631 "src/corec.y"
    {
      printf("[DEBUG] Ajout d'un appel de fonction dans la liste des arguments.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1942 "src/corec.tab.c"
    break;

  case 64: /* LCALL: LCALL VIRG PRECINST  */
#line 637 "src/corec.y"
    {
      printf("[DEBUG] Ajout d'une référence relative dans la liste des arguments.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 1952 "src/corec.tab.c"
    break;

  case 65: /* LCALL: CALL  */
#line 643 "src/corec.y"
    {
      printf("[DEBUG] Appel de fonction comme premier argument.\n");
      (yyval.node) = ast_new_node("LCALL", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1962 "src/corec.tab.c"
    break;

  case 66: /* LCALL: PRECINST  */
#line 649 "src/corec.y"
    {
      printf("[DEBUG] Référence relative comme premier argument.\n");
      (yyval.node) = ast_new_node("LCALL", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 1972 "src/corec.tab.c"
    break;

  case 67: /* PRECINST: PCT ENTIER  */
#line 659 "src/corec.y"
    {
      printf("[DEBUG] Référence relative : %% %d reconnue.\n", (yyvsp[0].num));
      char buffer[20];
      sprintf(buffer, "%d", (yyvsp[0].num));
      (yyval.node) = ast_new_node("PRECINST", buffer);
    }
#line 1983 "src/corec.tab.c"
    break;

  case 68: /* ARRAYREF: ID CROO ELIST CROF  */
#line 670 "src/corec.y"
    {
      printf("[DEBUG] Référence au tableau '%s'.\n", (yyvsp[-3].str));
      (yyval.node) = ast_new_node("ARRAYREF", (yyvsp[-3].str));
      add_child((yyval.node), (yyvsp[-1].node));
    }
#line 1993 "src/corec.tab.c"
    break;

  case 69: /* ELIST: ELIST VIRG E  */
#line 680 "src/corec.y"
    {
      printf("[DEBUG] Ajout d'un indice à la liste des indices.\n");
      add_child((yyvsp[-2].node), (yyvsp[0].node));
      (yyval.node) = (yyvsp[-2].node);
    }
#line 2003 "src/corec.tab.c"
    break;

  case 70: /* ELIST: E  */
#line 686 "src/corec.y"
    {
      printf("[DEBUG] Indice unique reconnu.\n");
      (yyval.node) = ast_new_node("ELIST", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 2013 "src/corec.tab.c"
    break;

  case 71: /* E: E PLUS T  */
#line 696 "src/corec.y"
    {
      printf("[DEBUG] Expression arithmétique : addition reconnue.\n");
      (yyval.node) = ast_new_node("ADD", NULL);
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 2024 "src/corec.tab.c"
    break;

  case 72: /* E: E MOINS T  */
#line 703 "src/corec.y"
    {
      printf("[DEBUG] Expression arithmétique : soustraction reconnue.\n");
      (yyval.node) = ast_new_node("SUB", NULL);
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 2035 "src/corec.tab.c"
    break;

  case 73: /* E: MOINS E  */
#line 710 "src/corec.y"
    {
      printf("[DEBUG] Négation arithmétique reconnue.\n");
      (yyval.node) = ast_new_node("NEG", NULL);
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 2045 "src/corec.tab.c"
    break;

  case 74: /* E: T  */
#line 716 "src/corec.y"
    {
      printf("[DEBUG] Terme reconnu.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 2054 "src/corec.tab.c"
    break;

  case 75: /* T: T MUL F  */
#line 725 "src/corec.y"
    {
      printf("[DEBUG] Multiplication reconnue.\n");
      (yyval.node) = ast_new_node("MUL", NULL);
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 2065 "src/corec.tab.c"
    break;

  case 76: /* T: T DIV F  */
#line 732 "src/corec.y"
    {
      printf("[DEBUG] Division reconnue.\n");
      (yyval.node) = ast_new_node("DIV", NULL);
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 2076 "src/corec.tab.c"
    break;

  case 77: /* T: T MOD F  */
#line 739 "src/corec.y"
    {
      printf("[DEBUG] Modulo reconnu.\n");
      (yyval.node) = ast_new_node("MOD", NULL);
      add_child((yyval.node), (yyvsp[-2].node));
      add_child((yyval.node), (yyvsp[0].node));
    }
#line 2087 "src/corec.tab.c"
    break;

  case 78: /* T: F  */
#line 746 "src/corec.y"
    {
      printf("[DEBUG] Facteur reconnu.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 2096 "src/corec.tab.c"
    break;

  case 79: /* F: PARO E PARF  */
#line 755 "src/corec.y"
    {
      printf("[DEBUG] Expression entre parenthèses reconnue.\n");
      (yyval.node) = (yyvsp[-1].node);
    }
#line 2105 "src/corec.tab.c"
    break;

  case 80: /* F: ID  */
#line 760 "src/corec.y"
    {
      printf("[DEBUG] Identifiant reconnu : '%s'.\n", (yyvsp[0].str));
      (yyval.node) = ast_new_node("VAR", (yyvsp[0].str));
    }
#line 2114 "src/corec.tab.c"
    break;

  case 81: /* F: CALL  */
#line 765 "src/corec.y"
    {
      printf("[DEBUG] Appel de fonction reconnu comme facteur.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 2123 "src/corec.tab.c"
    break;

  case 82: /* F: ARRAYREF  */
#line 770 "src/corec.y"
    {
      printf("[DEBUG] Référence à un tableau comme facteur.\n");
      (yyval.node) = (yyvsp[0].node);
    }
#line 2132 "src/corec.tab.c"
    break;

  case 83: /* F: ENTIER  */
#line 775 "src/corec.y"
    {
      printf("[DEBUG] Constante entière : %d reconnue.\n", (yyvsp[0].num));
      char buffer[20];
      snprintf(buffer, sizeof(buffer), "%d", (yyvsp[0].num));
      (yyval.node) = ast_new_node("CONST", buffer);
    }
#line 2143 "src/corec.tab.c"
    break;

  case 84: /* F: FLOTTANT  */
#line 782 "src/corec.y"
    {
      printf("[DEBUG] Constante flottante : %f reconnue.\n", (yyvsp[0].fval));
      char buffer[20];
      snprintf(buffer, sizeof(buffer), "%f", (yyvsp[0].fval));
      (yyval.node) = ast_new_node("CONST", buffer);
    }
#line 2154 "src/corec.tab.c"
    break;


#line 2158 "src/corec.tab.c"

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

#line 790 "src/corec.y"


/* -----------------------------------------------------------
   GESTION DES ERREURS
   ----------------------------------------------------------- */
void yyerror(const char *s)
{
    fprintf(stderr, "[Ligne %d] Erreur syntaxique: %s\n", lineno, s);
    if (yychar == 0) {
        fprintf(stderr, "Explication: Fin de fichier inattendue. Peut-être une accolade fermante '}' ou un symbole manquant.\n");
    } else {
        fprintf(stderr, "Explication: Token inattendu '%s'.\n", yytext);
        switch (yychar) {
            case PROG:
                fprintf(stderr, "Attendu : Le mot-clé 'prog' doit commencer un programme COREC.\n");
                break;
            case DEF:
                fprintf(stderr, "Attendu : Le mot-clé 'def' pour définir une fonction.\n");
                break;
            case MAIN:
                fprintf(stderr, "Attendu : La fonction principale doit être définie comme 'def Main'.\n");
                break;
            case LOC_TOK:
                fprintf(stderr, "Attendu : 'Loc:' pour commencer la section de déclaration locale.\n");
                break;
            case DOM_TOK:
                fprintf(stderr, "Attendu : 'Dom:' pour définir l'espace de récurrence.\n");
                break;
            case REC_TOK:
                fprintf(stderr, "Attendu : 'Rec:' pour les calculs récurrents.\n");
                break;
            case '{':
                fprintf(stderr, "Attendu : Une ouverture d'accolade '{' pour commencer un bloc.\n");
                break;
            case '}':
                fprintf(stderr, "Attendu : Une fermeture d'accolade '}' pour terminer un bloc.\n");
                break;
            case '(':
                fprintf(stderr, "Attendu : Une parenthèse ouvrante '(' pour un appel ou une expression.\n");
                break;
            case ')':
                fprintf(stderr, "Attendu : Une parenthèse fermante ')' pour un appel ou une expression.\n");
                break;
            default:
                fprintf(stderr, "Erreur probable : Vérifiez la syntaxe proche de '%s'.\n", yytext);
                break;
        }
    }
    fprintf(stderr, "Conseil : Vérifiez les blocs ouverts '{' et fermés '}', ainsi que la structure des instructions.\n");
}


int main(int argc, char **argv)
{   FILE *f;
    if (argc > 1) {
        
        if (argc == 2){
        if(strcmp(argv[1], "-version") == 0){
             printf("Ce projet est réalisé par :\n JADI AHMED AMINE \n OTHMANE EL ALLAOUI \n ANASS SAMLI\n.");
             
        return 0;}
        else { 
        f = fopen(argv[1], "r");
        if (!f) {
            perror("Erreur d'ouverture de fichier");
            return 1;
        }}}
        
        else if (argc==3){
        f = fopen(argv[2], "r");
        if (!f) {
            perror("Erreur d'ouverture de fichier");
            return 1;
        }}
        else if (argc==4){
        f = fopen(argv[3], "r");
        if (!f) {
            perror("Erreur d'ouverture de fichier");
            return 1;
        }}}
       
        
        extern FILE *yyin;
        yyin = f;
    
    
    symtab = createSymbolTable();
    
    if(yyparse() == 0 && root_ast) {
          // ================== Vérifications pré-génération ==================
        printf("\n=== Vérification des dépendances fonctionnelles ===\n");
        /* Construction du graphe des dépendances à partir de l'AST :
           Cette fonction parcourt l'arbre et enregistre les appels de fonction dans la section 'Rec:' 
           de chaque fonction. */
        build_func_dependency(root_ast);
        /* Vérification de l'absence de cycles dans le graphe (parcours en profondeur) */
        verify_no_cycles();

        /* Affichage du graphe pour aider au débogage */
        display_func_dependencies();

        printf("\n=== Vérification des références aux indices de tableaux ===\n");
        /* Parcours de l'AST pour vérifier que toutes les références aux indices de tableaux
           utilisent des identifiants déclarés dans la section 'Dom:' */
        check_array_references(root_ast);

        printf("\n=== Vérification d'accessibilité des variables dans les sections 'Rec:' ===\n");
   
        check_all_rec_sections(root_ast, accessibleVars[0]);
        printf("\n=== Arbre Syntaxique Abstrait ===\n");
        display_ast(root_ast, 0);
        //par defat
        //generate_final_code("final_output.asm", root_ast);
        if(argc==4 && strcmp(argv[1],"-o")==0)
    		generate_final_code(argv[2],root_ast);
        
    }
    if(argc==3 && strcmp(argv[1],"-tos")==0)
    	displaySymbolTable(symtab);
    
    free_ast(root_ast);	
    freeSymbolTable(symtab);
    return 0;
}

