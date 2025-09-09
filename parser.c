#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "parser.h"

void nextToken(Parser *parser)
{
    getNextToken(parser->file, &parser->currentToken);
}

void initParser(Parser *parser, FILE *file)
{
    parser->file = file;
    nextToken(parser);
}

ASTNode *newNode(ASTNodeType type)
{
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    memset(node, 0, sizeof(ASTNode));
    node->type = type;
    return node;
}

ASTNode *parsePrimary(Parser *parser)
{
    ASTNode *node = NULL;
    if (parser->currentToken.type == TOKEN_IDENTIFIER) // For Parsing identiers as a, b, c
    {
        node = newNode(AST_IDENTIFIER);
        strcpy(node->name, parser->currentToken.text);
        nextToken(parser);
    }
    else if (parser->currentToken.type == TOKEN_NUMBER) // For Parsing numbers as 5, 10, 20
    {
        node = newNode(AST_NUMBER);
        node->value = atoi(parser->currentToken.text);
        nextToken(parser);
    }
    return node;
}

ASTNode *parseExpression(Parser *parser)
{
    ASTNode *left = parsePrimary(parser);
    if (parser->currentToken.type == TOKEN_PLUS || parser->currentToken.type == TOKEN_MINUS || parser->currentToken.type == TOKEN_EQUAL) // For Parsing operationn as +, -, ==
    {
        ASTNode *node = newNode(AST_OPERATION);
        strcpy(node->operation, parser->currentToken.text);
        nextToken(parser);
        node->left = left;
        node->right = parsePrimary(parser);
        return node;
    }
    return left;
}

ASTNode *parseStatement(Parser *parser)
{
    ASTNode *node = NULL;
    if (parser->currentToken.type == TOKEN_INT) // For Parsing statements like "int a;"  This expression is parsed 
    {
        nextToken(parser);
        if (parser->currentToken.type == TOKEN_IDENTIFIER)
        {
            node = newNode(AST_VAR_DECLARE);
            strcpy(node->name, parser->currentToken.text);
            nextToken(parser);
            if (parser->currentToken.type == TOKEN_SEMICOLON)
            {
                nextToken(parser);
            }
        }
    }

    else if (parser->currentToken.type == TOKEN_IDENTIFIER)
    {
        node = newNode(AST_ASSIGN);
        strcpy(node->name, parser->currentToken.text);
        nextToken(parser);

        if (parser->currentToken.type == TOKEN_ASSIGN)
        {
            nextToken(parser);
            node->right = parseExpression(parser);
            if (parser->currentToken.type == TOKEN_SEMICOLON)
            {
                nextToken(parser);
            }
        }
    }

    else if (parser->currentToken.type == TOKEN_IF)
    {
        node = newNode(AST_IF);
        nextToken(parser);

        if (parser->currentToken.type == TOKEN_LPAREN)
        {
            nextToken(parser);
            node->condition = parseExpression(parser);

            if (parser->currentToken.type == TOKEN_RPAREN)
            {
                nextToken(parser);
            }
        }

        if (parser->currentToken.type == TOKEN_LBRACE)
        {
            nextToken(parser);
            node->body = parseStatement(parser);

            ASTNode *current = node->body;

            while (parser->currentToken.type != TOKEN_RBRACE && parser->currentToken.type != TOKEN_EOF)
            {
                ASTNode *stmt = parseStatement(parser);

                if (stmt)
                {
                    current->next = stmt;
                    current = current->next;
                }
                else
                {
                    nextToken(parser);
                }
            }

            if (parser->currentToken.type == TOKEN_RBRACE)
            {
                nextToken(parser);
            }
        }

        if (parser->currentToken.type == TOKEN_ELSE)
        {
            nextToken(parser);
            node->elseBody = parseStatement(parser);

            ASTNode *current = node->elseBody;

            while (parser->currentToken.type != TOKEN_RBRACE && parser->currentToken.type != TOKEN_EOF)
            {
                ASTNode *stmt = parseStatement(parser);

                if (stmt)
                {
                    current->next = stmt;
                    current = current->next;
                }
                else
                {
                    nextToken(parser);
                }
            }

            if (parser->currentToken.type == TOKEN_RBRACE)
            {
                nextToken(parser);
            }
        }
    }

    return node;
}

ASTNode *parseProgram(Parser *parser)
{
    ASTNode *head = NULL;
    ASTNode *current = NULL;

    while (parser->currentToken.type != TOKEN_EOF)
    {
        ASTNode *stmt = parseStatement(parser);
        if (stmt)
        {
            if (!head)
            {
                head = stmt;
                current = stmt;
            }
            else
            {
                current->next = stmt;
                current = current->next;
            }
        }
        else
        {
            nextToken(parser);
        }
    }

    return head;
}

void printIndent(int indent)
{
    for (int i = 0; i < indent; i++)
    {
        printf("    ");
    }
}

void printAST(ASTNode *node, int indent)
{
    while (node)
    {
        printIndent(indent);

        switch (node->type)
        {
        case AST_VAR_DECLARE:
            printf("Vaiable Declared : %s\n", node->name);
            break;

        case AST_IDENTIFIER:
            printf("Identifier : %s\n", node->name);
            break;

        case AST_NUMBER:
            printf("Number : %d\n", node->value);
            break;

        case AST_ASSIGN:
            printf("Assign : %s =\n", node->name);
            if (node->right)
            {
                printAST(node->right, indent + 1);
            }
            break;

        case AST_OPERATION:
            printf("Operation : %s\n", node->operation);
            if (node->left)
            {
                printAST(node->left, indent + 1);
            }
            if (node->right)
            {
                printAST(node->right, indent + 1);
            }
            break;

        case AST_IF:
            printf("If Statement :\n");
            if (node->condition)
            {
                printIndent(indent + 1);
                printf("Condition :\n");
                printAST(node->condition, indent + 2);
            }
            if (node->body)
            {
                printIndent(indent + 1);
                printf("Then :\n");
                printAST(node->body, indent + 2);
            }
            if (node->elseBody)
            {
                printIndent(indent + 1);
                printf("Else :\n");
                printAST(node->elseBody, indent + 2);
            }
            break;

        default:
            printf("Unknown\n");
            break;
        }
        node = node->next;
    }
}