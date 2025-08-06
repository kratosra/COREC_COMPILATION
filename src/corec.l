%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "corec.tab.h"

int lineno = 1; /* Compteur global pour les lignes */
int debug = 1;  /* Activer ou désactiver le mode debug */
%}

%option noyywrap

%%
 /* ------------------------------------------------------------------
   COMMENTAIRES ET ESPACES
   ------------------------------------------------------------------ */
 /* Commentaires style C : on ignore tout */
"/*"([^*]|(\*+[^/]))*\*+"/"  { if (debug) printf("[Commentaire ignoré] Ligne %d\n", lineno); }

 /* Ignorer les espaces, tabulations */
[ \t\r]+                     { /* Rien */ }

 /* Gérer les nouvelles lignes */
\n                          { lineno++; if (debug) printf("[Nouvelle ligne] Ligne %d\n", lineno); }

 /* ------------------------------------------------------------------
   MOTS-CLÉS ET SYMBOLES COREC
   ------------------------------------------------------------------ */
"prog"         { if (debug) printf("[Mot-clé] PROG\n"); return PROG; }
"def"          { if (debug) printf("[Mot-clé] DEF\n"); return DEF; }
"Main"         { if (debug) printf("[Mot-clé] MAIN\n"); return MAIN; }
"Loc:"         { if (debug) printf("[Mot-clé] LOC_TOK\n"); return LOC_TOK; }
"Dom:"         { if (debug) printf("[Mot-clé] DOM_TOK\n"); return DOM_TOK; }
"Rec:"         { if (debug) printf("[Mot-clé] REC_TOK\n"); return REC_TOK; }
"in:"          { if (debug) printf("[Mot-clé] IN_TOK\n"); return IN_TOK; }
"out:"         { if (debug) printf("[Mot-clé] OUT_TOK\n"); return OUT_TOK; }
"inout:"       { if (debug) printf("[Mot-clé] INOUT_TOK\n"); return INOUT_TOK; }
"read"         { if (debug) printf("[Mot-clé] READ\n"); return READ; }
"print"        { if (debug) printf("[Mot-clé] PRINT\n"); return PRINT; }
"printstr"     { if (debug) printf("[Mot-clé] PRINTSTR\n"); return PRINTSTR; }
"in"           { if (debug) printf("[Mot-clé] IN\n"); return IN; }
 /* ------------------------------------------------------------------
   OPÉRATEURS D’AFFECTATION
   ------------------------------------------------------------------ */
"+="           { if (debug) printf("[Opérateur] PLUSEQ\n"); return PLUSEQ; }
"-="           { if (debug) printf("[Opérateur] MINUSEQ\n"); return MINUSEQ; }
"*="           { if (debug) printf("[Opérateur] MULEQ\n"); return MULEQ; }
"/="           { if (debug) printf("[Opérateur] DIVEQ\n"); return DIVEQ; }
"="            { if (debug) printf("[Opérateur] EQ\n"); return EQ; }

 /* ------------------------------------------------------------------
   OPÉRATEURS ARITHMÉTIQUES ET RELATIONNELS
   ------------------------------------------------------------------ */
"+"            { if (debug) printf("[Opérateur] PLUS\n"); return PLUS; }
"-"            { if (debug) printf("[Opérateur] MOINS\n"); return MOINS; }
"*"            { if (debug) printf("[Opérateur] MUL\n"); return MUL; }
"/"            { if (debug) printf("[Opérateur] DIV\n"); return DIV; }
"%"            { if (debug) printf("[Opérateur] MOD\n"); return MOD; }
"=="           { if (debug) printf("[Opérateur] DBL_EQ\n"); return DBL_EQ; }
"<"            { if (debug) printf("[Opérateur] LT\n"); return LT; }
">"            { if (debug) printf("[Opérateur] GT\n"); return GT; }
"<="           { if (debug) printf("[Opérateur] LE\n"); return LE; }
">="           { if (debug) printf("[Opérateur] GE\n"); return GE; }

 /* ------------------------------------------------------------------
   SYMBOLES
   ------------------------------------------------------------------ */
"{"            { if (debug) printf("[Symbole] ACCO\n"); return ACCO; }
"}"            { if (debug) printf("[Symbole] ACCF\n"); return ACCF; }
"("            { if (debug) printf("[Symbole] PARO\n"); return PARO; }
")"            { if (debug) printf("[Symbole] PARF\n"); return PARF; }
"["            { if (debug) printf("[Symbole] CROO\n"); return CROO; }
"]"            { if (debug) printf("[Symbole] CROF\n"); return CROF; }
";"            { if (debug) printf("[Symbole] PV\n"); return PV; }
","            { if (debug) printf("[Symbole] VIRG\n"); return VIRG; }
":"            { if (debug) printf("[Symbole] COLON\n"); return COLON; }
".."           { if (debug) printf("[Symbole] DOTDOT\n"); return DOTDOT; }
"?"            { if (debug) printf("[Symbole] QMARK\n"); return QMARK; }

 /* ------------------------------------------------------------------
   NOMBRES : ENTIERS ET FLOTTANTS
   ------------------------------------------------------------------ */
[0-9]+\.[0-9]+ { 
  if (debug) printf("[Nombre flottant] %s\n", yytext);
  yylval.fval = atof(yytext); 
  return FLOTTANT; 
}

[0-9]+         { 
  if (debug) printf("[Nombre entier] %s\n", yytext);
  yylval.num = atoi(yytext); 
  return ENTIER; 
}

 /* ------------------------------------------------------------------
   IDENTIFIANTS ET CHAÎNES
   ------------------------------------------------------------------ */
[a-zA-Z_][a-zA-Z0-9_]* { 
  if (debug) printf("[Identifiant] %s\n", yytext);
  yylval.str = strdup(yytext); 
  return ID; 
}

\"([^\"\\]|\\.)*\" { 
  if (debug) printf("[Chaîne] %s\n", yytext);
  yylval.str = strdup(yytext); 
  return CHAINE; 
}

 /* ------------------------------------------------------------------
   ERREUR GÉNÉRALE
   ------------------------------------------------------------------ */
. { 
  fprintf(stderr, "[Erreur] Caractère inconnu : '%s' (ligne %d)\n", yytext, lineno); 
}

%%

