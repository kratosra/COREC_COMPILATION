#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dependency.h"

/* Définition du graphe global des fonctions */
FuncDepNode *funcDepGraph[MAX_FUNCS];
int funcDepCount = 0;

/* Déclaration du tableau global pour les variables accessibles */
AccessibleVarList accessibleVars[MAX_FUNCS];

/* Ajoute ou retourne un noeud de fonction dans le graphe */
FuncDepNode *register_function(const char *fname) {
    for (int i = 0; i < funcDepCount; i++) {
        if (strcmp(funcDepGraph[i]->fname, fname) == 0) {
            return funcDepGraph[i];  // Fonction déjà enregistrée
        }
    }
    FuncDepNode *newNode = malloc(sizeof(FuncDepNode));
    if (!newNode) {
        perror("Erreur d'allocation pour newNode");
        exit(EXIT_FAILURE);
    }
    newNode->fname = strdup(fname);
    newNode->deps = malloc(MAX_FUNCS * sizeof(FuncDepNode *));
    if (!newNode->deps) {
        perror("Erreur d'allocation pour deps");
        exit(EXIT_FAILURE);
    }
    newNode->num_deps = 0;
    newNode->state = 0;
    funcDepGraph[funcDepCount++] = newNode;
    return newNode;
}

/* Enregistre une dépendance entre deux fonctions */
void register_dependency(FuncDepNode *from, FuncDepNode *to) {
    from->deps[from->num_deps++] = to;
}

/* Traite récursivement un nœud de la section Rec et ajoute les dépendances */
void process_func_dependencies(ast *rec, const char *fname) {
    if (!rec) return;
    for (int i = 0; i < rec->nb_children; i++) {
        ast *node = rec->children[i];
        if (strcmp(node->type, "function_call") == 0) {
            char *calledFname = node->val;
            if (calledFname && strcmp(fname, calledFname) != 0) {
                FuncDepNode *caller = register_function(fname);
                FuncDepNode *callee = register_function(calledFname);
                register_dependency(caller, callee);
            }
            /* Traiter récursivement les arguments */
            for (int j = 0; j < node->nb_children; j++) {
                if (node->children[j]) {
                    process_func_dependencies(node->children[j], fname);
                }
            }
        } else {
            process_func_dependencies(node, fname);
        }
    }
}

/* Parcourt l'AST et construit le graphe des dépendances fonctionnelles */
void build_func_dependency(ast *root) {
    if (!root) return;
    if (strcmp(root->type, "fonction") == 0) {
        char *fname = root->val;
        /* Supposons que la section Rec est le 4ème enfant */
        ast *rec = root->children[3];
        process_func_dependencies(rec, fname);
    }
    for (int i = 0; i < root->nb_children; i++) {
        build_func_dependency(root->children[i]);
    }
}

/* Détection récursive de cycle dans le graphe */
int detect_cycle(FuncDepNode *node) {
    if (node->state == 2)
        return 1;
    if (node->state == 1)
        return 0;
    node->state = 2;
    for (int i = 0; i < node->num_deps; i++) {
        if (detect_cycle(node->deps[i]))
            return 1;
    }
    node->state = 1;
    return 0;
}

/* Vérifie s'il existe un cycle dans l'ensemble du graphe */
int verify_no_cycles() {
    for (int i = 0; i < funcDepCount; i++) {
        for (int j = 0; j < funcDepCount; j++) {
            funcDepGraph[j]->state = 0;
        }
        if (detect_cycle(funcDepGraph[i])) {
            printf("Erreur: Dépendance circulaire détectée.\n");
            display_func_dependencies();
            exit(1);
        }
    }
    return 0;
}

/* Affiche le graphe des dépendances */
void display_func_dependencies() {
    printf("Graphe des dépendances :\n");
    for (int i = 0; i < funcDepCount; i++) {
        printf("Fonction %s appelle : ", funcDepGraph[i]->fname);
        if (funcDepGraph[i]->num_deps == 0) {
            printf("Aucune\n");
        } else {
            for (int j = 0; j < funcDepGraph[i]->num_deps; j++) {
                printf("%s ", funcDepGraph[i]->deps[j]->fname);
            }
            printf("\n");
        }
    }
}

/* ---- Gestion des variables accessibles ---- */
void register_accessible_var(AccessibleVar vars[], int *count, const char *varName, const char *accessType) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(vars[i].varName, varName) == 0) {
            return;
        }
    }
    vars[*count].varName = strdup(varName);
    vars[*count].accessType = strdup(accessType);
    (*count)++;
}

int is_var_registered(const char *varName, AccessibleVar vars[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(varName, vars[i].varName) == 0) {
            return 1;
        }
    }
    return 0;
}

void print_registered_vars(AccessibleVar vars[], int count, const char *funcName) {
    printf("Variables accessibles dans la fonction '%s':\n", funcName);
    if (count == 0) {
        printf("  Aucune variable accessible.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("  [%d] %s (%s)\n", i, vars[i].varName, vars[i].accessType);
    }
    printf("\n");
}


void validate_indices(ast *elistNode) {
    if (!elistNode || strcmp(elistNode->type, "ELIST") != 0)
        return;
    for (int i = 0; i < elistNode->nb_children; i++) {
        ast *child = elistNode->children[i];
        if (child && strcmp(child->type, "variable") == 0) {
            if (!is_var_registered(child->val, accessibleVars[0].vars, accessibleVars[0].count)) {
                fprintf(stderr, "Erreur : L'indice %s n'est pas défini dans Dom\n", child->val);
                exit(1);
            }
        }
    }
}

void check_array_references(ast *node) {
    if (!node) return;
    if (strcmp(node->type, "ARRAYREF") == 0) {
        if (node->nb_children > 0) {
            ast *elist = node->children[0];
            validate_indices(elist);
        }
    }
    for (int i = 0; i < node->nb_children; i++) {
        check_array_references(node->children[i]);
    }
}

void extract_vars(ast *node, const char *accessType, AccessibleVar vars[], int *count) {
    if (!node) return;
    if (strcmp(node->type, "ID_ARG") == 0 ||
        strcmp(node->type, "VAR") == 0 ||
        strcmp(node->type, "ARRAY_DECL") == 0) {
        register_accessible_var(vars, count, node->val, accessType);
    }
    for (int i = 0; i < node->nb_children; i++) {
        extract_vars(node->children[i], accessType, vars, count);
    }
}

void add_type_to_vars(ast *root, AccessibleVar vars[], int *count) {
    if (!root) return;
    if (strcmp(root->type, "SECTIONARGS") == 0) {
        char *accessType = root->val;
        for (int i = 0; i < root->nb_children; i++) {
            extract_vars(root->children[i], accessType, vars, count);
        }
    }
}

void verify_vars_in_rec(ast *rec, AccessibleVar vars[], int accessibleCount, const char *funcName) {
    if (!rec) return;
    for (int i = 0; i < rec->nb_children; i++) {
        ast *node = rec->children[i];
        if (strcmp(node->type, "VAR") == 0 ||
            strcmp(node->type, "ARRAY_DECL") == 0 ||
            strcmp(node->type, "DOMAIN") == 0 ||
            strcmp(node->type, "READ") == 0) {
            char *vname = node->val;
            int found = 0;
            for (int j = 0; j < accessibleCount; j++) {
                if (strcmp(vname, vars[j].varName) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("Erreur : La variable '%s' dans la section Rec de la fonction '%s' n'est pas accessible.\n", vname, funcName);
                exit(1);
            }
        } else {
            verify_vars_in_rec(node, vars, accessibleCount, funcName);
        }
    }
}

void check_all_rec_sections(ast *root, AccessibleVarList accessibleVars) {
    if (!root) return;
    if (strcmp(root->type, "fonction") == 0) {
        char *fname = root->val;
        ast *rec = root->children[3]; // Supposons que c'est la section Rec
        AccessibleVar localVars[100];
        int localCount = 0;
        
        verify_vars_in_rec(rec, localVars, localCount, fname);
    }
    for (int i = 0; i < root->nb_children; i++) {
        check_all_rec_sections(root->children[i], accessibleVars);
    }
}

