#ifndef SEMANTICS_H
#define SEMANTICS_H

#include "parser.h"

#define MAX_SYMBOLS 100


typedef struct{
    char name[MAX_SYMBOLS];
    int type;
}Symbol;

typedef struct{
    Symbol symbols[MAX_SYMBOLS];
    int count;
}SymbolTable;

void initSymbolTable(SymbolTable* table);
void analyzeAST(ASTNode* node, SymbolTable* table);

#endif