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

#ifndef YY_YY_SRC_COREC_TAB_H_INCLUDED
# define YY_YY_SRC_COREC_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    PROG = 258,                    /* PROG  */
    DEF = 259,                     /* DEF  */
    MAIN = 260,                    /* MAIN  */
    LOC_TOK = 261,                 /* LOC_TOK  */
    DOM_TOK = 262,                 /* DOM_TOK  */
    REC_TOK = 263,                 /* REC_TOK  */
    IN_TOK = 264,                  /* IN_TOK  */
    IN = 265,                      /* IN  */
    OUT_TOK = 266,                 /* OUT_TOK  */
    INOUT_TOK = 267,               /* INOUT_TOK  */
    READ = 268,                    /* READ  */
    PRINT = 269,                   /* PRINT  */
    PRINTSTR = 270,                /* PRINTSTR  */
    ID = 271,                      /* ID  */
    ENTIER = 272,                  /* ENTIER  */
    FLOTTANT = 273,                /* FLOTTANT  */
    CHAINE = 274,                  /* CHAINE  */
    PLUS = 275,                    /* PLUS  */
    MOINS = 276,                   /* MOINS  */
    MUL = 277,                     /* MUL  */
    DIV = 278,                     /* DIV  */
    MOD = 279,                     /* MOD  */
    EQ = 280,                      /* EQ  */
    PLUSEQ = 281,                  /* PLUSEQ  */
    MINUSEQ = 282,                 /* MINUSEQ  */
    MULEQ = 283,                   /* MULEQ  */
    DIVEQ = 284,                   /* DIVEQ  */
    LT = 285,                      /* LT  */
    GT = 286,                      /* GT  */
    LE = 287,                      /* LE  */
    GE = 288,                      /* GE  */
    DBL_EQ = 289,                  /* DBL_EQ  */
    ACCO = 290,                    /* ACCO  */
    ACCF = 291,                    /* ACCF  */
    PARO = 292,                    /* PARO  */
    PARF = 293,                    /* PARF  */
    CROO = 294,                    /* CROO  */
    CROF = 295,                    /* CROF  */
    PV = 296,                      /* PV  */
    VIRG = 297,                    /* VIRG  */
    COLON = 298,                   /* COLON  */
    DOTDOT = 299,                  /* DOTDOT  */
    QMARK = 300,                   /* QMARK  */
    PCT = 301                      /* PCT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 34 "src/corec.y"

    char *str;         /* Pour ID, CHAINE */
    int  num;          /* Pour ENTIER */
    float fval;        /* Pour FLOTTANT */
    struct ast *node;  /* Pour les nœuds d'AST */

#line 117 "src/corec.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_SRC_COREC_TAB_H_INCLUDED  */
