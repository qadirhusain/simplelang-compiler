#include <stdio.h>
#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"

#define MAX_TOKEN_LEN 100

typedef enum{
    AST_IDENTIFIER,
    AST_IF,
    AST_ELSE,
    AST_NUMBER,
    AST_VAR_DECLARE,
    AST_ASSIGN,
    AST_OPERATION
}ASTNodeType;

typedef struct ASTNode ASTNode;  //Forward Declaration to use in the struct below

struct ASTNode{
    ASTNodeType type;
    char name[100];
    int value;
    char operation[3];       //For handling +, -, ==
    ASTNode* left;
    ASTNode* right;
    ASTNode* condition;
    ASTNode* body;
    ASTNode* elseBody;
    ASTNode* next;
};

typedef struct{
    FILE* file;
    Token currentToken;
} Parser;

void initParser(Parser* parser, FILE* file);
ASTNode* parseProgram(Parser* parser);
void printAST(ASTNode* node, int indent);

#endif