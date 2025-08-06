#ifndef FUNC_DEP_H
#define FUNC_DEP_H

#include "treesyn.h"
#include "symtab.h"

#define MAX_FUNCS 100

/* Structure représentant une fonction dans le graphe des dépendances */
typedef struct FuncDepNode {
    char *fname;                           /* Nom de la fonction */
    struct FuncDepNode **deps;             /* Tableau dynamique de pointeurs vers les fonctions appelées */
    int num_deps;                          /* Nombre de dépendances */
    int state;                             /* Pour la détection de cycles : 0 = non visité, 1 = visité, 2 = en cours de visite */
} FuncDepNode;

/* Graphe global des fonctions */
extern FuncDepNode *funcDepGraph[MAX_FUNCS];
extern int funcDepCount;

/* Prototypes des fonctions pour la gestion du graphe des dépendances */
FuncDepNode *register_function(const char *fname);
void register_dependency(FuncDepNode *from, FuncDepNode *to);
void process_func_dependencies(ast *rec, const char *fname);
void build_func_dependency(ast *root);
int detect_cycle(FuncDepNode *node);
int verify_no_cycles();
void display_func_dependencies();

/* Structures pour la gestion des variables accessibles */
typedef struct {
    char *varName;
    char *accessType;  /* "in", "inout", "out", etc. */
} AccessibleVar;

typedef struct {
    AccessibleVar vars[100];
    int count;
    char funcName[100];
} AccessibleVarList;

extern AccessibleVarList accessibleVars[MAX_FUNCS];

/* Prototypes pour la gestion des variables accessibles */
void register_accessible_var(AccessibleVar vars[], int *count, const char *varName, const char *accessType);
int is_var_registered(const char *varName, AccessibleVar vars[], int count);
void print_registered_vars(AccessibleVar vars[], int count, const char *funcName);
void validate_indices(ast *elistNode);
void check_array_references(ast *node);
void extract_vars(ast *node, const char *accessType, AccessibleVar vars[], int *count);
void add_type_to_vars(ast *root, AccessibleVar vars[], int *count);
void verify_vars_in_rec(ast *rec, AccessibleVar vars[], int accessibleCount, const char *funcName);
void check_all_rec_sections(ast *root, AccessibleVarList accessibleVars);

#endif /* FUNC_DEP_H */

