#include <stdio.h>
#ifndef LEXER_H
#define LEXER_H

#define MAX_TOKEN_LEN 100

typedef enum{
    TOKEN_INT,  //DONE
    TOKEN_IDENTIFIER,  //DONE
    TOKEN_IF,  //DONE
    TOKEN_ELSE,  //DONE
    TOKEN_NUMBER,  //DONE
    TOKEN_ASSIGN,  //DONE
    TOKEN_EQUAL,  //DONE
    TOKEN_LPAREN,  //DONE
    TOKEN_RPAREN,  //DONE
    TOKEN_LBRACE,  //DONE
    TOKEN_RBRACE,  //DONE
    TOKEN_SEMICOLON,  //DONE
    TOKEN_EOF,  //DONE
    TOKEN_PLUS, //DONE
    TOKEN_MINUS,  //DONE
    TOKEN_UNKNOWN,
}TokenType;

typedef struct{
    char text[MAX_TOKEN_LEN];
    TokenType type;
}Token;

void getNextToken(FILE* file, Token* token);

#endif