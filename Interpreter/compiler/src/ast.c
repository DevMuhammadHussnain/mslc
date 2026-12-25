#include "ast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ASTNode *ast_create(ASTNodeType type, const char *value)
{
    ASTNode *node = malloc(sizeof(*node));

    if (node == NULL) return NULL;

    node->type = type;
    node->flags = 0;
    node->line = 0;
    node->column = 0;
    node->value = NULL;
    node->left = NULL;
    node->right = NULL;
    node->next = NULL;
    node->else_branch = NULL;

    if (value != NULL) {
        size_t length = strlen(value);
        node->value = malloc(length + 1);

        if (node->value == NULL) {
            free(node);
            return NULL;
        }

        memcpy(node->value, value, length + 1);
    }

    return node;
}

void ast_free(ASTNode *node)
{
    if (node == NULL) return;

    ast_free(node->left);
    ast_free(node->right);
    ast_free(node->else_branch);
    ast_free(node->next);

    free(node->value);
    free(node);
}

void ast_print(const ASTNode *node, int depth)
{
    if (node == NULL) return;

    for (int i = 0; i < depth; i++) printf("  ");

    switch (node->type) {
        case AST_NUMBER:
            printf("NUMBER: %s\n", node->value);
            break;
        case AST_STRING:
            printf("STRING: %s\n", node->value);
            break;
        case AST_BOOLEAN:
            printf("BOOLEAN: %s\n", node->value);
            break;
        case AST_IDENTIFIER:
            printf("IDENTIFIER: %s\n", node->value);
            break;
        case AST_VARIABLE_DECLARATION:
            printf("VARIABLE: %s\n", node->value);
            break;
        case AST_SHOW:
            printf("SHOW\n");
            break;
        case AST_BINARY:
            printf("BINARY OPERATOR: %s\n", node->value);
            break;
        case AST_IF:
            printf("IF\n");
            break;
        case AST_REPEAT:
            printf("REPEAT\n");
            break;

        case AST_WHILE:
            printf("WHILE\n");
            break;

        case AST_BREAK:
            printf("BREAK\n");
            break;

        case AST_CONTINUE:
            printf("CONTINUE\n");
            break;
        case AST_FUNCTION_DECLARATION:
            printf("FUNCTION: %s\n", node->value);
            break;
        case AST_FUNCTION_CALL:
            printf("FUNCTION CALL: %s\n", node->value);
            break;
        case AST_RETURN:
            printf("RETURN\n");
            break;
        case AST_CLASS_DECLARATION:
            printf("CLASS: %s\n", node->value);
            break;
        case AST_METHOD_DECLARATION:
            printf("METHOD: %s\n", node->value);
            break;
        case AST_OBJECT_CREATION:
            printf("OBJECT: %s\n", node->value);
            break;
        case AST_MEMBER_ACCESS:
            printf("MEMBER: %s\n", node->value);
            break;
        case AST_MEMBER_ASSIGNMENT:
            printf("SET MEMBER\n");
            break;
        case AST_METHOD_CALL:
            printf("METHOD CALL: %s\n", node->value);
            break;
        case AST_IMPORT:
            printf("IMPORT: %s\n", node->value);
            break;
        case AST_EXPORT:
            printf("EXPORT\n");
            break;
        case AST_ASK:
            printf("ASK: %s\n", node->value);
            break;
    }

    if (node->type == AST_IF) {
        ast_print(node->left, depth + 1);

        for (int i = 0; i < depth; i++) printf("  ");
        printf("THEN BLOCK:\n");
        ast_print(node->right, depth + 1);

        if (node->else_branch != NULL) {
            for (int i = 0; i < depth; i++) printf("  ");
            printf("OTHERWISE BLOCK:\n");
            ast_print(node->else_branch, depth + 1);
        }
    } else if (node->type == AST_FUNCTION_DECLARATION) {
        for (int i = 0; i < depth; i++) printf("  ");
        printf("FUNCTION BODY:\n");
        ast_print(node->right, depth + 1);
    } else if (node->type == AST_REPEAT) {
        for (int i = 0; i < depth; i++) printf("  ");
        printf("COUNT:\n");
        ast_print(node->left, depth + 1);

        for (int i = 0; i < depth; i++) printf("  ");
        printf("LOOP BODY:\n");
        ast_print(node->right, depth + 1);
    } else if (node->type == AST_WHILE) {
        for (int i = 0; i < depth; i++) printf("  ");
        printf("CONDITION:\n");
        ast_print(node->left, depth + 1);

        for (int i = 0; i < depth; i++) printf("  ");
        printf("LOOP BODY:\n");
        ast_print(node->right, depth + 1);
    } else {
        ast_print(node->left, depth + 1);
        ast_print(node->right, depth + 1);
    }

    ast_print(node->next, depth);
}
