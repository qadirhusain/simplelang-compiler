#include <stdio.h>
#include <string.h>
#include "semantics.h"

void initSymbolTable(SymbolTable *table)
{
    table->count = 0;
}

int lookup(SymbolTable *table, char *name)
{
    for (int i = 0; i < table->count; i++)
    {
        if (strcmp(table->symbols[i].name, name) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void insert(SymbolTable *table, char *name)
{
    if (table->count < MAX_SYMBOLS)
    {
        strcpy(table->symbols[table->count].name, name);
        table->symbols[table->count].type = 0;
        table->count++;
    }
}

void analyzeAST(ASTNode *node, SymbolTable *table)
{
    while (node)
    {
        switch (node->type)
        {
        case AST_VAR_DECLARE:
            if (lookup(table, node->name))
            {
                printf("Semantic Error. Variable %s redeclared.\n", node->name);
            }
            else
            {
                insert(table, node->name);
            }

            break;

        case AST_ASSIGN:
            if (!lookup(table, node->name))
            {
                printf("Semantic Error. Variable %s use before declaration.\n", node->name);
            }

            break;

        case AST_IF:
            if (node->condition)
            {
                analyzeAST(node->condition, table);
            }
            if (node->body)
            {
                analyzeAST(node->body, table);
            }
            if (node->elseBody)
            {
                analyzeAST(node->elseBody, table);
            }

            break;

        case AST_OPERATION:
            if (node->left)
            {
                analyzeAST(node->left, table);
            }
            if (node->right)
            {
                analyzeAST(node->right, table);
            }

            break;

        default:
            break;
        }
        node = node->next;
    }
}