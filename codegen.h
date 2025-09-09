#include <stdio.h>
#ifndef CODEGEN_H
#define CODEGEN_H
#include "parser.h"

#define MAX_VARS 128

typedef struct{
    char name[100];
    int addr;
}Varslot;

typedef struct{
    Varslot vars[MAX_VARS];
    int varCount;
    int nextAddress;
    int labelCounter;
    FILE* file;
}CodegenContext;

void initCodegen(FILE* file, CodegenContext* ctx);
void generateCode(ASTNode* program, CodegenContext* ctx);

#endif