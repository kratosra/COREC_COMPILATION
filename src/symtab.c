#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

// Création d'une table des symboles
SymbolTable* createSymbolTable() {
    SymbolTable* table = (SymbolTable*)malloc(sizeof(SymbolTable));
    table->symbols = (Symbol*)malloc(10 * sizeof(Symbol)); // Capacité initiale de 10
    table->count = 0;
    table->capacity = 10;
    return table;
}

// Libération de la mémoire de la table des symboles
void freeSymbolTable(SymbolTable* table) {
    for (int i = 0; i < table->count; i++) {
        free(table->symbols[i].name);
        free(table->symbols[i].dataType);
        free(table->symbols[i].attributes);
    }
    free(table->symbols);
    free(table);
}

// Insertion d'un symbole dans la table
bool insertSymbol(SymbolTable* table, const char* name, SymbolType type, const char* dataType, int scope, const char* attributes) {
    // Vérification si le symbole existe déjà
   
    // Agrandissement de la capacité si nécessaire
    if (table->count >= table->capacity) {
        table->capacity *= 2;
        table->symbols = (Symbol*)realloc(table->symbols, table->capacity * sizeof(Symbol));
    }

    // Création d'une nouvelle entrée
    Symbol* symbol = &table->symbols[table->count++];
    symbol->name = strdup(name);
    symbol->type = type;
    symbol->dataType = strdup(dataType);
    symbol->scope = scope;
    symbol->attributes = strdup(attributes);

    return true;
}

// Recherche d'un symbole par son nom
Symbol* findSymbol(const SymbolTable* table, const char* name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            return &table->symbols[i];
        }
    }
    return NULL; // Symbole non trouvé
}
Symbol* findSymbolByScope(const SymbolTable* table, const char* name, int scope) {
    if (table == NULL || name == NULL) {
        return NULL;
    }

    for (int i = 0; i < table->count; i++) {
        if (table->symbols[i].scope == scope && strcmp(table->symbols[i].name, name) == 0) {
            return &table->symbols[i];
        }
    }

    return NULL; // Symbole non trouvé
}
// Affichage de la table des symboles
void displaySymbolTable(const SymbolTable* table) {
    printf("Table des symboles:\n");
    printf("Name\tType\tDataType\tScope\n");
    for (int i = 0; i < table->count; i++) {
        printf("%s\t%s\t%s\t%d\n",
            table->symbols[i].name,
            table->symbols[i].type == SYMBOL_VAR ? "Variable" : "Function",
            table->symbols[i].dataType,
            table->symbols[i].scope
            );
    }
}

