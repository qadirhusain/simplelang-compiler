#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantics.h"
#include "codegen.h"

// void printTokens(FILE* file, Token token){

//     do
//     {
//         getNextToken(file, &token);
//         switch (token.type)
//         {
//         case TOKEN_INT:
//             printf("Token text: %s and Token type: TOKEN_INT\n", token.text);
//             break;

//         case TOKEN_IDENTIFIER:
//             printf("Token text: %s and Token type: TOKEN_IDENTIFIER\n", token.text);
//             break;

//         case TOKEN_IF:
//             printf("Token text: %s and Token type: TOKEN_IF\n", token.text);
//             break;

//         case TOKEN_ELSE:
//             printf("Token text: %s and Token type: TOKEN_ELSE\n", token.text);
//             break;

//         case TOKEN_NUMBER:
//             printf("Token text: %s and Token type: TOKEN_NUMBER\n", token.text);
//             break;

//         case TOKEN_ASSIGN:
//             printf("Token text: %s and Token type: TOKEN_ASSIGN\n", token.text);
//             break;

//         case TOKEN_EQUAL:
//             printf("Token text: %s and Token type: TOKEN_EQUAL\n", token.text);
//             break;

//         case TOKEN_LPAREN:
//             printf("Token text: %s and Token type: TOKEN_LPAREN\n", token.text);
//             break;

//         case TOKEN_RPAREN:
//             printf("Token text: %s and Token type: TOKEN_RPAREN\n", token.text);
//             break;

//         case TOKEN_LBRACE:
//             printf("Token text: %s and Token type: TOKEN_LBRACE\n", token.text);
//             break;

//         case TOKEN_RBRACE:
//             printf("Token text: %s and Token type: TOKEN_RBRACE\n", token.text);
//             break;

//         case TOKEN_SEMICOLON:
//             printf("Token text: %s and Token type: TOKEN_SEMICOLON\n", token.text);
//             break;

//         case TOKEN_PLUS:
//             printf("Token text: %s and Token type: TOKEN_PLUS\n", token.text);
//             break;

//         case TOKEN_MINUS:
//             printf("Token text: %s and Token type: TOKEN_MINUS\n", token.text);
//             break;

//         case TOKEN_EOF:
//             printf("Token text: %s and Token type: TOKEN_EOF\n", token.text);
//             break;

//         default:
//             printf("Token text: %s and Token type: TOKEN_UNKOWN\n", token.text);
//             break;
//         }
//     } while (token.type != TOKEN_EOF);
// }

int main()
{
    FILE *file = fopen("input.sl", "r");
    if (!file)
    {
        perror("File cannot be opened!!");
        return 1;
    }

    // Token token;
    // printTokens(file, token);

    Parser parser;
    initParser(&parser, file);
    ASTNode* program = parseProgram(&parser);

    printf("Printing the Abstract Syntac Tree For the Simple Lang Program : \n");
    printAST(program, 0);

    printf("Analyzing Semantics\n");

    SymbolTable table;
    initSymbolTable(&table);
    analyzeAST(program, &table);

    fclose(file);

    FILE* outputASM = fopen("program.asm", "w");
    if (!outputASM)
    {
        perror("File cannot be opened!!");
        return 1;
    }

    printf("Code Generation: \n");

    CodegenContext ctx;
    initCodegen(outputASM, &ctx);
    generateCode(program, &ctx);
    fclose(outputASM);

    return 0;
}

//gcc lexer.c parser.c semantics.c codegen.c main.c -o simplelang
//./simplelang
// LEXER COMPLETED
// NEXT-UP PARSER
// PARSER COMPLETED
// NEXT-UP SEMANTICS