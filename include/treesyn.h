#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Définition de la structure de l'arbre syntaxique
typedef struct ast {
    char *type;               // Type du nœud (par exemple : "Expression", "Identifiant", etc.)
    char *val;                // Valeur associée (par exemple : le nom d'une variable ou la valeur d'une constante)
    struct ast *left;         // Sous-arbre gauche (si applicable)
    struct ast *right;        // Sous-arbre droit (si applicable)
    struct ast **children;    // Liste des enfants (si applicable)
    int nb_children;          // Nombre d'enfants
} ast;

// Prototypes des fonctions
ast *ast_new_node(char *type, char *val);
void add_child(ast *parent, ast *child);
void display_ast(ast *node, int depth);
void free_ast(ast *node);

// Déclaration de la racine globale de l'AST
extern ast *root_ast;

#endif

