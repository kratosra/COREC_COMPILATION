#include "treesyn.h"

// Fonction pour créer un nouveau nœud
ast *ast_new_node(char *type, char *val) {
    ast *node = (ast *)malloc(sizeof(ast));
    if (!node) {
        perror("malloc failure");
        exit(EXIT_FAILURE);
    }
    node->type = strdup(type); // Copier le type
    node->val = val ? strdup(val) : NULL; // Copier la valeur si elle n'est pas NULL
    node->left = NULL;
    node->right = NULL;
    node->children = NULL;
    node->nb_children = 0;
    return node;
}

// Fonction pour ajouter un enfant à un nœud
void add_child(ast *parent, ast *child) {
    if (!parent || !child) return;
    parent->children = (ast **)realloc(parent->children, sizeof(ast *) * (parent->nb_children + 1));
    if (!parent->children) {
        perror("realloc failure");
        exit(EXIT_FAILURE);
    }
    parent->children[parent->nb_children++] = child;
}

// Fonction pour afficher l'arbre syntaxique (récursif)
void display_ast(ast *node, int depth) {
    if (!node) return;

    // Afficher l'indentation en fonction de la profondeur
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }

    // Afficher le nœud
    printf(" %s", node->type);
    if (node->val) {
        printf(", Val: %s", node->val);
    }
    printf("\n");

    // Afficher les enfants
    for (int i = 0; i < node->nb_children; i++) {
        display_ast(node->children[i], depth + 1);
    }
}

// Fonction pour libérer la mémoire d'un nœud et de ses enfants
void free_ast(ast *node) {
    if (!node) return;

    // Libérer les enfants
    for (int i = 0; i < node->nb_children; i++) {
        free_ast(node->children[i]);
    }

    // Libérer le tableau des enfants
    free(node->children);

    // Libérer les chaînes de caractères
    free(node->type);
    if (node->val) free(node->val);

    // Libérer le nœud
    free(node);
}

