#include <stdio.h>
#include <string.h>
#include "codegen.h"

#define VAR_START_ADDRESS 16
#define TEMP_ADDRESS0 248 // a random number for emitting binary oprations as +, -, ==
#define TEMP_ADDRESS1 249

void initCodegen(FILE *file, CodegenContext *ctx)
{
    ctx->file = file;
    ctx->labelCounter = 0;
    ctx->varCount = 0;
    ctx->nextAddress = VAR_START_ADDRESS;
}

int findVar(CodegenContext *ctx, char *name)
{
    for (int i = 0; i < ctx->varCount; i++)
    {
        if (strcmp(ctx->vars[i].name, name) == 0)
        {
            return ctx->vars[i].addr;
        }
    }
    return -1;
}

int addVar(CodegenContext *ctx, char *name)
{
    if (ctx->varCount >= MAX_VARS)
    {
        return VAR_START_ADDRESS;
    }

    int addr = ctx->nextAddress++;
    strcpy(ctx->vars[ctx->varCount].name, name);
    ctx->vars[ctx->varCount].addr = addr;
    ctx->varCount++;
    return addr;
}

int getVarAddress(CodegenContext *ctx, char *name)
{
    int addr = findVar(ctx, name);
    if (addr >= 0)
    {
        return addr;
    }

    return addVar(ctx, name);
}

void makeLabel(CodegenContext *ctx, char *out, int size)
{
    snprintf(out, size, "L%d", ctx->labelCounter++);
}

void emitExpression(CodegenContext *ctx, ASTNode *node); // Forward Declaration

void emitLoadIdentifier(CodegenContext *ctx, char *name)
{
    int addr = getVarAddress(ctx, name);
    fprintf(ctx->file, "mov A M %d\n", addr);
}

void emitLoadNumber(CodegenContext *ctx, int value)
{
    fprintf(ctx->file, "ldi A %d\n", value);
}

void emitBinary(CodegenContext *ctx, ASTNode *node)
{
    emitExpression(ctx, node->left);
    fprintf(ctx->file, "mov M A %d\n", TEMP_ADDRESS0); // Evaluating node->right to register A

    emitExpression(ctx, node->right);
    fprintf(ctx->file, "mov B M %d\n", TEMP_ADDRESS0); // Evaluating node->right to register B

    if (strcmp(node->operation, "+") == 0)
    {
        fprintf(ctx->file, "add\n");
    }
    else if (strcmp(node->operation, "-") == 0)
    {
        fprintf(ctx->file, "sub\n");
    }
    else if (strcmp(node->operation, "==") == 0)
    {
        fprintf(ctx->file, "cmp\n");
    }
}

void emitExpression(CodegenContext *ctx, ASTNode *node)
{
    if (!node)
    {
        return;
    }

    switch (node->type)
    {
    case AST_NUMBER:
        emitLoadNumber(ctx, node->value);
        break;

    case AST_IDENTIFIER:
        emitLoadIdentifier(ctx, node->name);
        break;

    case AST_OPERATION:
        emitBinary(ctx, node);
        break;

    default:
        break;
    }
}

void emitVarDecl(ASTNode *node, CodegenContext *ctx)
{
    (void)getVarAddress(ctx, node->name);
}

void emitAssign(CodegenContext *ctx, ASTNode *node)
{
    int addr = getVarAddress(ctx, node->name);

    if (node->right->type == AST_OPERATION && strcmp(node->right->operation, "==") == 0)
    {
        fprintf(stderr, "Error: cannot assign result of '==' into a variable\n");
        return;
    }

    emitExpression(ctx, node->right);
    fprintf(ctx->file, "mov M A %d\n", addr);
}

void emitIf(CodegenContext *ctx, ASTNode *node)
{
    char elseLabel[16];
    char endLabel[16];
    makeLabel(ctx, elseLabel, sizeof(elseLabel));
    makeLabel(ctx, endLabel, sizeof(endLabel));

    if (node->condition && node->condition->type == AST_OPERATION && strcmp(node->condition->operation, "==") == 0)
    {
        emitBinary(ctx, node->condition);
        fprintf(ctx->file, "jne %s\n", elseLabel);

        for (ASTNode *stmt = node->body; stmt; stmt = stmt->next)
        {
            switch (stmt->type)
            {
            case AST_VAR_DECLARE:
                emitVarDecl(stmt, ctx);
                break;

            case AST_ASSIGN:
                emitAssign(ctx, stmt);
                break;

            case AST_IF:
                emitIf(ctx, stmt);
                break;

            default:
                break;
            }
        }
        fprintf(ctx->file, "jmp %s\n", endLabel);

        // Emitting else label
        fprintf(ctx->file, "%s:\n", elseLabel);
        for (ASTNode *stmt = node->elseBody; stmt; stmt = stmt->next)
        {
            switch (stmt->type)
            {
            case AST_VAR_DECLARE:
                emitVarDecl(stmt, ctx);
                break;

            case AST_ASSIGN:
                emitAssign(ctx, stmt);
                break;

            case AST_IF:
                emitIf(ctx, stmt);
                break;

            default:
                break;
            }
        }
        fprintf(ctx->file, "%s:\n", endLabel);
    }
}

void generateCode(ASTNode *program, CodegenContext *ctx)
{
    for (ASTNode *stmt = program; stmt; stmt = stmt->next)
    {
        switch (stmt->type)
        {
        case AST_VAR_DECLARE:
            emitVarDecl(stmt, ctx);
            break;

        case AST_ASSIGN:
            emitAssign(ctx, stmt);
            break;

        case AST_IF:
            emitIf(ctx, stmt);
            break;

        default:
            break;
        }
    }
    fprintf(ctx->file, "hlt\n");
}