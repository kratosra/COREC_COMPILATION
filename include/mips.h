#ifndef MIPS_H
#define MIPS_H

#include <stdio.h>
#include "treesyn.h"

/* 
 * Premier parcours : 
 * parcourt l’AST et collecte toutes les chaînes
 * (ex: nœuds PRINTSTR). 
 * On les stocke dans une table pour pouvoir
 * les déclarer en .data.
 */
void store_strings(ast *node);

/* 
 * Génére le code MIPS complet dans 'output_filename' 
 * en deux phases :
 *  1) store_strings(root_ast) pour la section .data
 *  2) écrire la section .text et parcourir 
 *     l'AST pour émettre les instructions 
 *     (READ, PRINT, etc.).
 */
void generate_final_code(const char *output_filename, ast *root_ast);

/*
 * Parcourt récursivement l’AST pour la **deuxième** passe,
 * et génère les instructions MIPS (READ, PRINT, etc.)
 * dans la section .text.
 * (Dans le code ci-dessous, on l'appelle generate_node_instructions)
 */
void generate_mips_code(ast *node, FILE *out);

#endif /* MIPS_H */

