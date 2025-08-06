%{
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
%}

%union {
    char *str;         /* Pour ID, CHAINE */
    int  num;          /* Pour ENTIER */
    float fval;        /* Pour FLOTTANT */
    struct ast *node;  /* Pour les nœuds d'AST */
}

/* ------------------------------------------------------------------
   Déclarations de tokens (terminaux)
   ------------------------------------------------------------------ */
%token PROG       /* "prog" */
%token DEF        /* "def"  */
%token MAIN       /* "Main" */
%token LOC_TOK    /* "Loc:" */
%token DOM_TOK    /* "Dom:" */
%token REC_TOK    /* "Rec:" */
%token IN_TOK     /* "in:" ou "in" */
%token IN         /* "in" */
%token OUT_TOK    /* "out:" ou "out" */
%token INOUT_TOK  /* "inout:" */
%token READ
%token PRINT
%token PRINTSTR
%token <str> ID         /* identificateur */
%token <num> ENTIER
%token <fval> FLOTTANT
%token <str> CHAINE     /* pour printstr(...) */

/* Opérateurs arithmétiques purs (pour expressions) */
%token PLUS       /* + */
%token MOINS      /* - */
%token MUL        /* * */
%token DIV        /* / */
%token MOD        /* % */

/* Opérateurs d'affectation */
%token EQ         /* = */
%token PLUSEQ     /* += */
%token MINUSEQ    /* -= */
%token MULEQ      /* *= */
%token DIVEQ      /* /= */

/* Opérateurs relationnels */
%token LT         /* < */
%token GT         /* > */
%token LE         /* <= */
%token GE         /* >= */
%token DBL_EQ     /* == */

/* Autres symboles ponctuels */
%token ACCO       /* '{' */
%token ACCF       /* '}' */
%token PARO       /* '(' */
%token PARF       /* ')' */
%token CROO       /* '[' */
%token CROF       /* ']' */
%token PV         /* ';' */
%token VIRG       /* ',' */
%token COLON      /* ':' */
%token DOTDOT     /* '..' => ex: [E..E] */
%token QMARK      /* '?' */
%token PCT        /* '%' pour %1, %2, etc. */

/* ------------------------------------------------------------------
   Déclaration de précédence
   ------------------------------------------------------------------ */
%left PLUS MOINS
%left MUL DIV MOD
%left DBL_EQ LT GT LE GE
%right QMARK COLON

/* Déclaration des types pour les non-terminaux (retournant un AST) */
%type <node> PROG_RULE LFONC FONC LOC LDECL DECL ARRAY ARGS LARGS SECTIONARGS ARGLIST ELTARG DOM DOMLIST D REC BLOCKINST LISTEI I E T F COND B OPREL DLIST AOP CALL LCALL PRECINST ARRAYREF ELIST EQ MAIN

/* Point d'entrée */
%start PROG_RULE

%%

/* ------------------------------------------------------------------
   GRAMMAIRE COREC avec intégration de l'AST
   ------------------------------------------------------------------ */

/* PROG_RULE -> 'prog' ID '{' LFONC 'def' 'Main' '{' LOC DOM REC '}' '}' */
PROG_RULE
  : PROG ID ACCO LFONC DEF MAIN ACCO LOC DOM REC ACCF ACCF
    { 

      root_ast = ast_new_node("PROGRAM", $2);
      add_child(root_ast, $4);           /* LFONC */
      $6=ast_new_node("MAIN", "Main");
      add_child($6, $8); /* ARGS */
      add_child($6, $9); /* LOC */
      add_child($6, $10); /* DOM */
     
      add_child(root_ast, $6);
      
      printf("Programme '%s' reconnu.\n", $2);
      insertSymbol(symtab, "Main", SYMBOL_FUNC, "void", scope_global, "");
    }
  ;

/* LFONC -> LFONC FONC | epsilon */
LFONC
  : LFONC FONC
    {
      printf("[DEBUG] Nouvelle fonction ajoutée.\n");
      add_child($1, $2);
      $$ = $1;
    }
  | /* epsilon */
    {
      printf("[DEBUG] Fin de la liste de fonctions.\n");
      $$ = ast_new_node("FUNCTIONS", NULL);
    }
  ;

/* FONC -> DEF ID '{' ARGS LOC DOM REC '}' */
FONC
  : DEF ID ACCO ARGS LOC DOM REC ACCF
    {
      functionCount++;
      current_scope = functionCount;
      printf("[DEBUG] Fonction '%s' reconnue à la ligne %d, scope = %d.\n", $2, lineno, current_scope);
      
      insertSymbol(symtab, $2, SYMBOL_FUNC, "void", current_scope, "");
      
      $$ = ast_new_node("FUNCTION", $2);
      add_child($$, $4); /* ARGS */
      add_child($$, $5); /* LOC */
      add_child($$, $6); /* DOM */
      add_child($$, $7); /* REC */
      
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
      add_type_to_vars($4, accessiblevarlist[current_scope].vars, &accessiblevarlist[current_scope].count);
      add_type_to_vars($5, accessiblevarlist[current_scope].vars, &accessiblevarlist[current_scope].count);
      add_type_to_vars($6, accessiblevarlist[current_scope].vars, &accessiblevarlist[current_scope].count);
      
      /* Optionnel : affichage pour débogage de la liste des variables accessibles pour la fonction */
      print_registered_vars(accessiblevarlist[current_scope].vars, accessiblevarlist[current_scope].count, $2);
    }
  ;

/* LOC -> 'Loc:' LDECL | 'Loc:' | epsilon */
LOC
  : LOC_TOK LDECL
    {
      flag_loc = 1;
      $$ = ast_new_node("LOC", NULL);
      add_child($$, $2);
     
      printf("[DEBUG] Déclarations locales reconnues.\n");
    }
  | LOC_TOK
    {
      printf("[DEBUG] Section 'Loc:' vide reconnue.\n");
      $$ = ast_new_node("LOC", NULL);
    }
  | /* epsilon */
    {
      printf("[DEBUG] Section 'Loc:' absente.\n");
      $$ = ast_new_node("LOC", NULL);
    }
  ;

/* LDECL -> LDECL ',' DECL | DECL */
LDECL
  : LDECL VIRG DECL
    {
      printf("[DEBUG] Nouvelle déclaration ajoutée.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | DECL
    {
      printf("[DEBUG] Déclaration reconnue.\n");
      $$ = ast_new_node("DECL_LIST", NULL);
      add_child($$, $1);
    }
  ;

/* DECL -> ID | ID '=' E | ARRAY */
DECL
  : ID
    { 
      printf("[DEBUG] Déclaration de l'identifiant '%s'.\n", $1);
      $$ = ast_new_node("VAR_DECL", $1);
      {
        char attr[10] = "";
        if(flag_loc) strcpy(attr, "Loc");
        insertSymbol(symtab, $1, SYMBOL_VAR, "int", current_scope, attr);
      }
    }
  | ID EQ E
    {
      //printf("[DEBUG] Affectation reconnue : %s = ...\n", $1);
      //$$ = ast_new_node("ASSIGN", $1);
      //add_child($$, $3);
      //insertSymbol(symtab, $1, SYMBOL_VAR, "int", current_scope, "");
       printf("[DEBUG] Affectation reconnue : %s = ...\n", $1);
      $$ = ast_new_node("VAR_DECL", $1);
      add_child($$,$3);
      insertSymbol(symtab, $1, SYMBOL_VAR, "int", current_scope, "");
    }
  | ARRAY
    {
      printf("[DEBUG] Tableau déclaré.\n");
      $$ = $1;
    }
  ;

/* ARRAY -> '(' ID ',' DLIST ')' */
ARRAY
  : PARO ID VIRG DLIST PARF
    {
      printf("[DEBUG] Tableau '%s' déclaré avec liste de dimensions.\n", $2);
      $$ = ast_new_node("ARRAY_DECL", $2);
      /* Parcours du nœud DLIST pour ajouter chaque dimension individuellement comme enfant du nœud ARRAY_DECL */
      for (int i = 0; i < $4->nb_children; i++) {
      printf("-----------------------------------------------------------------");
          add_child($$, $4->children[i]);
          
          printf("this is children %s\n", $4->children[i]->val);
      }
      display_ast($$, $4->nb_children);
    }
  ;

/* DLIST -> DLIST ',' E | E */
DLIST
  : DLIST VIRG E
    {
      printf("[DEBUG] Dimension ajoutée à la liste.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | E
    {
      printf("[DEBUG] Dimension reconnue.\n");
      $$ = ast_new_node("DLIST", NULL);
      add_child($$, $1);
    }
  ;

/* ARGS -> '[' SECTIONARGS LARGS ']' | '[' ']' */
ARGS
  : CROO SECTIONARGS LARGS CROF
    { 
      printf("[DEBUG] Arguments de fonction reconnus.\n");
      $$ = ast_new_node("ARGS", NULL);
      add_child($$, $2);
      add_child($$, $3);
    }
  | CROO CROF
    {
      printf("[DEBUG] Arguments de fonction vides reconnus.\n");
      $$ = ast_new_node("ARGS", NULL);
    }
  ;

/* LARGS -> LARGS ';' SECTIONARGS | epsilon */
LARGS
  : LARGS PV SECTIONARGS
    {
      add_child($1, $3);
      $$ = $1;
    }
  | /* epsilon */
    {
      $$ = ast_new_node("LARGS", NULL);
    }
  ;

/* SECTIONARGS -> 'in:' ARGLIST | 'out:' ARGLIST | 'inout:' ARGLIST */
SECTIONARGS
  : IN_TOK ARGLIST
    { 
      flag_in = 0;
      printf("[DEBUG] Arguments 'in:' reconnus.\n");
      $$ = ast_new_node("SECTIONARGS", "in");
      add_child($$, $2);
    }
  | OUT_TOK ARGLIST
    { 
      flag_out = 0;
      printf("[DEBUG] Arguments 'out:' reconnus.\n");
      $$ = ast_new_node("SECTIONARGS", "out");
      add_child($$, $2);
    }
  | INOUT_TOK ARGLIST
    { 
      flag_inout = 0;
      printf("[DEBUG] Arguments 'inout:' reconnus.\n");
      $$ = ast_new_node("SECTIONARGS", "inout");
      add_child($$, $2);
    }
  ;

/* ARGLIST -> ARGLIST ',' ELTARG | ELTARG */
ARGLIST
  : ARGLIST VIRG ELTARG
    {
      printf("[DEBUG] Nouvel argument ajouté à la liste.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | ELTARG
    {
      printf("[DEBUG] Argument reconnu.\n");
      $$ = ast_new_node("ARGLIST", NULL);
      add_child($$, $1);
    }
  ;

/* ELTARG -> ARRAY | ID */
ELTARG
  : ARRAY
    {
      char attr[10] = "";
      if(flag_in) strcpy(attr, "in");
      else if(flag_out) strcpy(attr, "out");
      else if(flag_inout) strcpy(attr, "inout");
      insertSymbol(symtab, $1->val, SYMBOL_VAR, "array", current_scope, attr);
      $$ = $1;
    }
  | ID
    {
      char attr[10] = "";
      if(flag_in) strcpy(attr, "in");
      else if(flag_out) strcpy(attr, "out");
      else if(flag_inout) strcpy(attr, "inout");
      insertSymbol(symtab, $1, SYMBOL_VAR, "int", current_scope, attr);
      $$ = ast_new_node("ID_ARG", $1);
    }
  ;

/* DOM -> 'Dom:' DOMLIST | 'Dom:' | epsilon */
DOM
  : DOM_TOK DOMLIST
    {
      printf("[DEBUG] Section 'Dom:' reconnue.\n");
      $$ = ast_new_node("DOM", NULL);
      add_child($$, $2);
    }
  | DOM_TOK
    {
      printf("[DEBUG] Section 'Dom:' vide reconnue.\n");
      $$ = ast_new_node("DOM", NULL);
    }
  | /* epsilon */
    {
      $$ = ast_new_node("DOM", NULL);
    }
  ;

/* DOMLIST -> DOMLIST ',' D | D */
DOMLIST
  : DOMLIST VIRG D
    {
      printf("[DEBUG] Nouvel domaine ajouté à la liste.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | D
    {
      printf("[DEBUG] Domaine reconnu.\n");
      $$ = ast_new_node("DOMLIST", NULL);
      add_child($$, $1);
    }
  ;

/* D -> ID 'in' '[' E '..' E ']' */
D
  : ID IN CROO E DOTDOT E CROF
    {
      printf("[DEBUG] Domaine : %s in [..] reconnu.\n", $1);
      $$ = ast_new_node("DOMAIN", $1);
      add_child($$, $4); /* borne inférieure */
      add_child($$, $6); /* borne supérieure */
    }
  ;

/* REC -> 'Rec:' BLOCKINST */
REC
  : REC_TOK BLOCKINST
    {
      printf("[DEBUG] Section 'Rec:' reconnue.\n");
      $$ = ast_new_node("REC", NULL);
      add_child($$, $2);
    }
  ;

/* BLOCKINST -> '{' LISTEI '}' | I */
BLOCKINST
  : ACCO LISTEI ACCF
    {
      printf("[DEBUG] Bloc d'instructions reconnu.\n");
      $$ = ast_new_node("BLOCKINST", NULL);
      add_child($$, $2);
    }
  | I
    {
      printf("[DEBUG] Instruction unique reconnue.\n");
      $$ = ast_new_node("BLOCKINST", NULL);
      add_child($$, $1);
    }
  ;

/* LISTEI -> LISTEI ';' I | I */
LISTEI
  : LISTEI PV I
    {
      printf("[DEBUG] Nouvelle instruction ajoutée dans la liste d'instructions.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | I
    {
      printf("[DEBUG] Instruction reconnue.\n");
      $$ = ast_new_node("LISTEI", NULL);
      add_child($$, $1);
    }
  ;

/* I : instructions diverses */
I
  : COND
    {
      printf("[DEBUG] Condition reconnue.\n");
      $$ = $1;
    }
  | ID AOP E
    {
      printf("[DEBUG] Affectation reconnue : %s (opération).\n", $1);
      $$ = ast_new_node("ASSIGN", $1);
      add_child($$,$2);
      add_child($2, $3);
    }
  | ARRAYREF AOP E
    {
      printf("[DEBUG] Affectation à un tableau reconnue.\n");
      $$ = ast_new_node("ARRAY_ASSIGN", NULL);
      add_child($$, $1);
      add_child($$, $3);
    }
  | CALL
    {
      printf("[DEBUG] Appel de fonction reconnu.\n");
      $$ = $1;
    }
  | READ PARO ID PARF
    {
      printf("[DEBUG] Lecture avec 'read' de la variable '%s'.\n", $3);
      $$ = ast_new_node("READ", $3);
    }
  | PRINT PARO ID PARF
    {
      printf("[DEBUG] Impression de la variable '%s'.\n", $3);
      $$ = ast_new_node("PRINT", $3);
    }
  | PRINT PARO CALL PARF
    {
      printf("[DEBUG] Impression du résultat d'un appel de fonction.\n");
      $$ = ast_new_node("PRINT", NULL);
      add_child($$, $3);
    }
  | PRINT PARO PRECINST PARF
    {
      printf("[DEBUG] Impression d'une référence relative.\n");
      $$ = ast_new_node("PRINT", NULL);
      add_child($$, $3);
    }
  | PRINTSTR PARO CHAINE PARF
    {
      printf("[DEBUG] Impression de la chaîne de caractères : %s.\n", $3);
      $$ = ast_new_node("PRINTSTR", $3);
    }
  ;

/* AOP -> opérateurs d'affectation */
AOP
  : EQ
    {
      printf("[DEBUG] Opérateur d'affectation : '='.\n");
      $$ = ast_new_node("OP_EQ", "=");
    }
  | PLUSEQ
    {
      printf("[DEBUG] Opérateur d'affectation : '+='.\n");
      $$ = ast_new_node("OP_PLUSEQ", "+=");
    }
  | MINUSEQ
    {
      printf("[DEBUG] Opérateur d'affectation : '-='.\n");
      $$ = ast_new_node("OP_MINUSEQ", "-=");
    }
  | MULEQ
    {
      printf("[DEBUG] Opérateur d'affectation : '*='.\n");
      $$ = ast_new_node("OP_MULEQ", "*=");
    }
  | DIVEQ
    {
      printf("[DEBUG] Opérateur d'affectation : '/='.\n");
      $$ = ast_new_node("OP_DIVEQ", "/=");
    }
  ;

/* COND -> E OPREL E '?' B ':' B */
COND
  : E OPREL E QMARK B COLON B
    {
      printf("[DEBUG] Condition reconnue avec opérateur relationnel.\n");
      $$ = ast_new_node("COND", NULL);
      add_child($$, $1);
      add_child($$, $3);
      add_child($$, $5);
      add_child($$, $7);
    }
  ;

/* B -> BLOCKINST | epsilon */
B
  : BLOCKINST
    {
      printf("[DEBUG] Bloc d'instructions reconnu comme partie de la condition.\n");
      $$ = $1;
    }
  | /* epsilon */
    {
      printf("[DEBUG] Partie optionnelle d'une condition (vide) reconnue.\n");
      $$ = ast_new_node("B", NULL);
    }
  ;

/* OPREL -> '<' | '>' | '<=' | '>=' | '==' */
OPREL
  : LT
    {
      printf("[DEBUG] Opérateur relationnel : '<'.\n");
      $$ = ast_new_node("OP", "<");
    }
  | GT
    {
      printf("[DEBUG] Opérateur relationnel : '>'.\n");
      $$ = ast_new_node("OP", ">");
    }
  | LE
    {
      printf("[DEBUG] Opérateur relationnel : '<='.\n");
      $$ = ast_new_node("OP", "<=");
    }
  | GE
    {
      printf("[DEBUG] Opérateur relationnel : '>='.\n");
      $$ = ast_new_node("OP", ">=");
    }
  | DBL_EQ
    {
      printf("[DEBUG] Opérateur relationnel : '=='.\n");
      $$ = ast_new_node("OP", "==");
    }
  ;

/* CALL -> ID '(' LCALL ')' | ID '(' ')' */
CALL
  : ID PARO LCALL PARF
    {
      printf("[DEBUG] Appel de fonction '%s' avec arguments.\n", $1);
      $$ = ast_new_node("CALL", $1);
      add_child($$, $3);
    }
  | ID PARO PARF
    {
      printf("[DEBUG] Appel de fonction '%s' sans arguments.\n", $1);
      $$ = ast_new_node("CALL", $1);
    }
  ;

/* LCALL -> LCALL ',' CALL | LCALL ',' PRECINST | CALL | PRECINST */
LCALL
  : LCALL VIRG CALL
    {
      printf("[DEBUG] Ajout d'un appel de fonction dans la liste des arguments.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | LCALL VIRG PRECINST
    {
      printf("[DEBUG] Ajout d'une référence relative dans la liste des arguments.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | CALL
    {
      printf("[DEBUG] Appel de fonction comme premier argument.\n");
      $$ = ast_new_node("LCALL", NULL);
      add_child($$, $1);
    }
  | PRECINST
    {
      printf("[DEBUG] Référence relative comme premier argument.\n");
      $$ = ast_new_node("LCALL", NULL);
      add_child($$, $1);
    }
  ;

/* PRECINST -> '%' ENTIER (ex: %1) */
PRECINST
  : PCT ENTIER
    {
      printf("[DEBUG] Référence relative : %% %d reconnue.\n", $2);
      char buffer[20];
      sprintf(buffer, "%d", $2);
      $$ = ast_new_node("PRECINST", buffer);
    }
  ;

/* ARRAYREF -> ID '[' ELIST ']' */
ARRAYREF
  : ID CROO ELIST CROF
    {
      printf("[DEBUG] Référence au tableau '%s'.\n", $1);
      $$ = ast_new_node("ARRAYREF", $1);
      add_child($$, $3);
    }
  ;

/* ELIST -> ELIST ',' E | E */
ELIST
  : ELIST VIRG E
    {
      printf("[DEBUG] Ajout d'un indice à la liste des indices.\n");
      add_child($1, $3);
      $$ = $1;
    }
  | E
    {
      printf("[DEBUG] Indice unique reconnu.\n");
      $$ = ast_new_node("ELIST", NULL);
      add_child($$, $1);
    }
  ;

/* Expressions arithmétiques */
E
  : E PLUS T
    {
      printf("[DEBUG] Expression arithmétique : addition reconnue.\n");
      $$ = ast_new_node("ADD", NULL);
      add_child($$, $1);
      add_child($$, $3);
    }
  | E MOINS T
    {
      printf("[DEBUG] Expression arithmétique : soustraction reconnue.\n");
      $$ = ast_new_node("SUB", NULL);
      add_child($$, $1);
      add_child($$, $3);
    }
  | MOINS E
    {
      printf("[DEBUG] Négation arithmétique reconnue.\n");
      $$ = ast_new_node("NEG", NULL);
      add_child($$, $2);
    }
  | T
    {
      printf("[DEBUG] Terme reconnu.\n");
      $$ = $1;
    }
  ;

/* T -> T '*' F | T '/' F | T '%' F | F */
T
  : T MUL F
    {
      printf("[DEBUG] Multiplication reconnue.\n");
      $$ = ast_new_node("MUL", NULL);
      add_child($$, $1);
      add_child($$, $3);
    }
  | T DIV F
    {
      printf("[DEBUG] Division reconnue.\n");
      $$ = ast_new_node("DIV", NULL);
      add_child($$, $1);
      add_child($$, $3);
    }
  | T MOD F
    {
      printf("[DEBUG] Modulo reconnu.\n");
      $$ = ast_new_node("MOD", NULL);
      add_child($$, $1);
      add_child($$, $3);
    }
  | F
    {
      printf("[DEBUG] Facteur reconnu.\n");
      $$ = $1;
    }
  ;

/* F -> '(' E ')' | ID | CALL | ARRAYREF | ENTIER | FLOTTANT */
F
  : PARO E PARF
    {
      printf("[DEBUG] Expression entre parenthèses reconnue.\n");
      $$ = $2;
    }
  | ID
    {
      printf("[DEBUG] Identifiant reconnu : '%s'.\n", $1);
      $$ = ast_new_node("VAR", $1);
    }
  | CALL
    {
      printf("[DEBUG] Appel de fonction reconnu comme facteur.\n");
      $$ = $1;
    }
  | ARRAYREF
    {
      printf("[DEBUG] Référence à un tableau comme facteur.\n");
      $$ = $1;
    }
  | ENTIER
    {
      printf("[DEBUG] Constante entière : %d reconnue.\n", $1);
      char buffer[20];
      snprintf(buffer, sizeof(buffer), "%d", $1);
      $$ = ast_new_node("CONST", buffer);
    }
  | FLOTTANT
    {
      printf("[DEBUG] Constante flottante : %f reconnue.\n", $1);
      char buffer[20];
      snprintf(buffer, sizeof(buffer), "%f", $1);
      $$ = ast_new_node("CONST", buffer);
    }
  ;

%%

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

