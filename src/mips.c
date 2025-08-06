#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mips.h"

/* ==================== Table pour stocker les chaînes et variables ==================== */
#define MAX_STRINGS 128

static struct {
    char  *original_str;       /* ex: "Entrez une valeur..." ou "NR" */
    char   label[32];          /* ex: var_0 ou str_0 */
} string_table[MAX_STRINGS];

static int  string_table_size   = 0;
static int  string_label_count  = 0;

/* ==================== Fonction is_string ==================== */
/*
 * Détermine si une chaîne est une chaîne de caractères ou une variable.
 * Implémentation simplifiée : suppose que les chaînes commencent et se terminent par des guillemets.
 */
static int is_string(const char *str) {
    if (str == NULL) return 0;
    size_t len = strlen(str);
    if (len < 2) return 0;
    return ((str[0] == '"' && str[len - 1] == '"') || (str[0] == '\'' && str[len - 1] == '\''));
}

/* ==================== Fonction strip_quotes ==================== */
/*
 * Supprime les guillemets d'une chaîne de caractères.
 * Suppose que la chaîne commence et se termine par des guillemets.
 */
static char* strip_quotes(const char *str) {
    if (!is_string(str)) return strdup(str); // Pas une chaîne, retourner une copie
    size_t len = strlen(str);
    char *stripped = malloc(len - 1); // Supprimer les deux guillemets
    if (!stripped) {
        fprintf(stderr, "Erreur : Allocation mémoire échouée dans strip_quotes.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(stripped, str + 1, len - 2);
    stripped[len - 2] = '\0';
    return stripped;
}

/* ==================== 1) Premier parcours : store_strings ==================== */
/*
 * Parcourt l’AST et repère les nœuds VAR_DECL et PRINTSTR 
 * (ou tout autre nœud contenant une variable ou une chaîne).
 * Génère un label unique (var_0, var_1, ..., str_0, str_1, ...) 
 * et stocke (variable/chaîne, label) dans string_table[].
 */
void store_strings(ast *node) {
    if (!node) return;

    if (strcmp(node->type, "VAR_DECL") == 0 && node->val) {
        /* On insère la variable node->val dans string_table. */
        if (string_table_size < MAX_STRINGS) {
            char labelName[32];
            sprintf(labelName, "var_%d", string_label_count++); // Génère des labels comme var_0, var_1, etc.

            string_table[string_table_size].original_str = strdup(node->val); // Duplique la chaîne
            if (!string_table[string_table_size].original_str) {
                fprintf(stderr, "Erreur : Allocation mémoire échouée pour la variable '%s'.\n", node->val);
                exit(EXIT_FAILURE);
            }
            strcpy(string_table[string_table_size].label, labelName);
            string_table_size++;
        } else {
            fprintf(stderr, "Trop de chaînes ou variables ! Augmentez MAX_STRINGS.\n");
            exit(EXIT_FAILURE); // Sortie en cas de dépassement
        }
    }
    else if (strcmp(node->type, "PRINTSTR") == 0 && node->val) {
        /* On insère la chaîne node->val dans string_table. */
        if (string_table_size < MAX_STRINGS) {
            char labelName[32];
            sprintf(labelName, "str_%d", string_label_count++); // Génère des labels comme str_0, str_1, etc.

            string_table[string_table_size].original_str = strdup(node->val); // Duplique la chaîne
            if (!string_table[string_table_size].original_str) {
                fprintf(stderr, "Erreur : Allocation mémoire échouée pour la chaîne '%s'.\n", node->val);
                exit(EXIT_FAILURE);
            }
            strcpy(string_table[string_table_size].label, labelName);
            string_table_size++;
        } else {
            fprintf(stderr, "Trop de chaînes ou variables ! Augmentez MAX_STRINGS.\n");
            exit(EXIT_FAILURE); // Sortie en cas de dépassement
        }
    }

    /* Parcours récursif des enfants */
    for (int i = 0; i < node->nb_children; i++) {
        store_strings(node->children[i]);
    }
}

/* ==================== Fonction find_label_for_string ==================== */
/*
 * Permet de retrouver le label associé à la chaîne 'str'.
 */
static const char* find_label_for_string(const char *str) {
    for (int i = 0; i < string_table_size; i++) {
        if (strcmp(string_table[i].original_str, str) == 0 && is_string(string_table[i].original_str)) {
            return string_table[i].label;
        }
    }
    return NULL;
}

/* ==================== Fonction find_label_for_variable ==================== */
/*
 * Permet de retrouver le label associé à la variable 'var'.
 */
static const char* find_label_for_variable(const char *var) {
    for (int i = 0; i < string_table_size; i++) {
        if (strcmp(string_table[i].original_str, var) == 0 && !is_string(string_table[i].original_str)) {
            return string_table[i].label;
        }
    }
    return NULL;
}

/* ==================== 2) Seconde passe : génération des instructions ==================== */

/* Prototypes de fonctions internes pour la seconde passe */
static void generate_node_instructions(ast *node, FILE *out);
static void generate_program(ast *node, FILE *out);
static void generate_function(ast *node, FILE *out);
static void generate_main(ast *node, FILE *out);

/* Instructions "PRINTSTR", "READ", "PRINT", "ASSIGN" */
static void generate_printstr(ast *node, FILE *out);
static void generate_read(ast *node, FILE *out);
static void generate_print(ast *node, FILE *out);
static void generate_assign(ast *node, FILE *out);

/* ==================== generate_mips_code(...) ==================== */
/*
 * Parcourt l’AST pour la seconde passe (après store_strings).
 * On émet les instructions MIPS pour PRINTSTR, READ, PRINT, 
 * ASSIGN, ainsi que pour PROGRAM, FUNCTION, MAIN, etc.
 */
void generate_mips_code(ast *node, FILE *out) {
    if (node) {
        generate_node_instructions(node, out);
    }
}

/* ==================== generate_node_instructions ==================== */
/*
 * Similaire à votre generate_node(...) initial, 
 * mais on l’appelle explicitement dans la 2e passe 
 * pour produire du code MIPS effectif.
 */
static void generate_node_instructions(ast *node, FILE *out) {
    if (!node) return;

    if (strcmp(node->type, "PROGRAM") == 0) {
        generate_program(node, out);
    }
    else if (strcmp(node->type, "FUNCTION") == 0) {
        generate_function(node, out);
    }
    else if (strcmp(node->type, "MAIN") == 0) {
        generate_main(node, out);
    }
    else if (strcmp(node->type, "PRINTSTR") == 0) {
        generate_printstr(node, out);
    }
    else if (strcmp(node->type, "READ") == 0) {
        generate_read(node, out);
    }
    else if (strcmp(node->type, "PRINT") == 0) {
        generate_print(node, out);
    }
    else if (strcmp(node->type, "ASSIGN") == 0) {
        generate_assign(node, out);
    }
    else {
        /* Parcours récursif par défaut */
        for (int i = 0; i < node->nb_children; i++) {
            generate_node_instructions(node->children[i], out);
        }
    }
}

/* ==================== generate_program ==================== */
static void generate_program(ast *node, FILE *out) {
    fprintf(out, "# -- PROGRAM: %s --\n", (node->val ? node->val : ""));
    for (int i = 0; i < node->nb_children; i++) {
        generate_node_instructions(node->children[i], out);
    }
    fprintf(out, "# -- FIN PROGRAM: %s --\n\n", (node->val ? node->val : ""));
}

/* ==================== generate_function ==================== */
static void generate_function(ast *node, FILE *out) {
    const char *func_name = node->val ? node->val : "func_unnamed";
    fprintf(out, "\n%s:\n", func_name);

    /* Prologue minimal */
    fprintf(out, "   # Prologue\n");
    fprintf(out, "   addi $sp, $sp, -8\n");
    fprintf(out, "   sw   $ra, 4($sp)\n");
    fprintf(out, "   sw   $fp, 0($sp)\n");
    fprintf(out, "   move $fp, $sp\n");

    /* Parcours des enfants */
    for (int i = 0; i < node->nb_children; i++) {
        generate_node_instructions(node->children[i], out);
    }

    /* Épilogue minimal */
    fprintf(out, "   # Épilogue\n");
    fprintf(out, "   move $sp, $fp\n");
    fprintf(out, "   lw   $fp, 0($sp)\n");
    fprintf(out, "   lw   $ra, 4($sp)\n");
    fprintf(out, "   addi $sp, $sp, 8\n");
    fprintf(out, "   jr $ra\n\n");
}

/* ==================== generate_main ==================== */
static void generate_main(ast *node, FILE *out) {
    fprintf(out, "# -- MAIN --\n");
    for (int i = 0; i < node->nb_children; i++) {
        generate_node_instructions(node->children[i], out);
    }
    fprintf(out, "# -- FIN MAIN --\n\n");
}

/* ==================== generate_printstr ==================== */
static void generate_printstr(ast *node, FILE *out) {
    fprintf(out, "   # printstr: %s\n", node->val ? node->val : "");

    /* On retrouve le label associé à node->val */
    const char *lbl = find_label_for_string(node->val);
    if (lbl) {
        fprintf(out, "   la  $a0, %s\n", lbl);
        fprintf(out, "   li  $v0, 4   # print_string\n");
        fprintf(out, "   syscall\n");
    } else {
        fprintf(stderr, "Erreur : Label pour la chaîne '%s' introuvable.\n", node->val);
    }
}

/* ==================== generate_read ==================== */
static void generate_read(ast *node, FILE *out) {
    if (!node->val) {
        fprintf(stderr, "Erreur : Le nœud READ n'a pas de variable cible.\n");
        return;
    }

    fprintf(out, "   # read(%s)\n", node->val);

    /* Charger le code syscall pour lire un entier */
    fprintf(out, "   li $v0, 5    # code syscall read_int\n");
    fprintf(out, "   syscall\n");
    fprintf(out, "   move $t0, $v0\n");

    /* Récupérer le label MIPS associé à la variable */
    const char *var_label = find_label_for_variable(node->val);
    if (!var_label) {
        fprintf(stderr, "Erreur : Variable '%s' non déclarée dans la table des symboles.\n", node->val);
        return;
    }
    else {
        fprintf(stderr, "DEBUG : Variable '%s' trouvée avec le label '%s'.\n", node->val, var_label);
    }

    /* Stocker la valeur lue dans la variable */
    fprintf(out, "   la $t1, %s\n", var_label);
    fprintf(out, "   sw $t0, 0($t1)\n");
}

/* ==================== generate_print ==================== */
static void generate_print(ast *node, FILE *out) {
    fprintf(out, "   # print(%s)\n", node->val ? node->val : "???");
    if (node->val) {
        /* Charger la variable dans $a0, 
           li $v0,1 => print_int, 
           syscall
         */
        const char *var_label = find_label_for_variable(node->val);
        if (!var_label) {
            fprintf(stderr, "Erreur : Variable '%s' non déclarée dans la table des symboles.\n", node->val);
            return;
        }
        fprintf(out, "   lw $a0, %s\n", var_label);
        fprintf(out, "   li $v0, 1\n");
        fprintf(out, "   syscall\n");

        /* Saut de ligne */
        fprintf(out, "   la  $a0, newline\n");
        fprintf(out, "   li  $v0, 4\n");
        fprintf(out, "   syscall\n");
    }
}

/* ==================== generate_assign ==================== */
static void generate_assign(ast *node, FILE *out) {
    if (node->nb_children != 2) {
        fprintf(stderr, "Erreur : Nœud ASSIGN avec nombre incorrect de enfants.\n");
        return;
    }

    ast *left = node->children[0];  // Variable cible
    ast *right = node->children[1]; // Valeur ou expression source

    if (strcmp(left->type, "IDENTIFIER") != 0) {
        fprintf(stderr, "Erreur : Le côté gauche d'une affectation doit être un IDENTIFIER.\n");
        return;
    }

    const char *var_name = left->val;
    const char *var_label = find_label_for_variable(var_name);
    if (!var_label) {
        fprintf(stderr, "Erreur : Variable '%s' non déclarée.\n", var_name);
        return;
    }

    fprintf(out, "   # Assignation: %s = ...\n", var_name);

    if (strcmp(right->type, "CONST_INT") == 0) { // Affectation d'une constante entière
        int value = atoi(right->val);
        fprintf(out, "   li $t0, %d      # Charger la constante %d dans $t0\n", value, value);
        fprintf(out, "   sw $t0, %s      # Stocker la valeur dans la variable %s\n", var_label, var_name);
    }
    else if (strcmp(right->type, "IDENTIFIER") == 0) { // Affectation d'une autre variable
        const char *src_var = right->val;
        const char *src_label = find_label_for_variable(src_var);
        if (!src_label) {
            fprintf(stderr, "Erreur : Variable source '%s' non déclarée.\n", src_var);
            return;
        }
        fprintf(out, "   lw $t0, %s      # Charger la valeur de %s dans $t0\n", src_label, src_var);
        fprintf(out, "   sw $t0, %s      # Stocker la valeur dans %s\n", var_label, var_name);
    }
    else {
        fprintf(stderr, "Erreur : Type d'expression non géré pour l'affectation.\n");
    }

    fprintf(out, "\n");
}

/* ==================== generate_final_code(...) ==================== */
void generate_final_code(const char *output_filename, ast *root_ast) {
    FILE *out = fopen(output_filename, "w");
    if (!out) {
        fprintf(stderr, "Erreur: impossible de créer le fichier %s\n", output_filename);
        return;
    }

    /* === Premier parcours : on collecte les chaînes et les variables === */
    store_strings(root_ast);

   
    /* === Écriture de l'en-tête MIPS === */
    fprintf(out,
        "#-----------------------------------------\n"
        "# Code MIPS généré par le compilateur COREC (2-pass)\n"
        "#-----------------------------------------\n\n"
        ".data\n"
    );

    /* Déclarer toutes les chaînes et variables en .data */
    for (int i = 0; i < string_table_size; i++) {
        /* Déterminer si c'est une chaîne ou une variable */
        if (is_string(string_table[i].original_str)) { // Implémenter is_string
            char *stripped = strip_quotes(string_table[i].original_str);
            fprintf(out, "%s: .asciiz \"%s\"\n", string_table[i].label, stripped);
            free(stripped); // Libérer la mémoire allouée par strip_quotes
        }
        else { // Supposons que c'est une variable entière
            fprintf(out, "%s: .word 0\n", string_table[i].label);
        }
    }

    /* Ex: newline, si nécessaire */
    fprintf(out, "newline: .asciiz \"\\n\"\n\n");

    /* Section .text */
    fprintf(out, ".text\n"
                 ".globl main\n\n"
                 "main:\n"
                 "   # === Seconde passe: instructions ===\n\n"
    );

    /* === Deuxième parcours : on génère les instructions === */
    generate_mips_code(root_ast, out);

    /* Fin du programme : syscall exit */
    fprintf(out,
        "\n   # Sortie du programme\n"
        "   li $v0, 10   # code syscall pour exit\n"
        "   syscall\n"
    );

    fclose(out);
}


