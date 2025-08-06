#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdbool.h>

// Définition du type des symboles
typedef enum {
    SYMBOL_VAR,   // Variable
    SYMBOL_FUNC   // Fonction
} SymbolType;

// Structure pour une entrée de la table des symboles
typedef struct {
    char* name;         // Nom du symbole
    SymbolType type;    // Type du symbole
    char* dataType;     // Type de données (ex : "int", "float", "array")
    int scope;          // Niveau de portée (ex : globale = 0, locale = 1+)
    char* attributes;   // Attributs (ex : "in", "out", "inout")
} Symbol;

// Structure de la table des symboles
typedef struct {
    Symbol* symbols;    // Liste des symboles
    int count;          // Nombre de symboles actuels
    int capacity;       // Capacité actuelle
} SymbolTable;

// Prototypes des fonctions
SymbolTable* createSymbolTable();
void freeSymbolTable(SymbolTable* table);
bool insertSymbol(SymbolTable* table, const char* name, SymbolType type, const char* dataType, int scope, const char* attributes);
Symbol* findSymbol(const SymbolTable* table, const char* name);
Symbol* findSymbolByScope(const SymbolTable* table, const char* name, int scope);
void displaySymbolTable(const SymbolTable* table);

#endif // SYMBOL_TABLE_H

