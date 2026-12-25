#ifndef ML_AST_H
#define ML_AST_H

#include <stddef.h>

typedef enum {
    AST_NUMBER,
    AST_STRING,
    AST_BOOLEAN,
    AST_IDENTIFIER,
    AST_VARIABLE_DECLARATION,
    AST_SHOW,
    AST_BINARY,
    AST_IF,
    AST_REPEAT,
    AST_WHILE,
    AST_BREAK,
    AST_CONTINUE,
    AST_FUNCTION_DECLARATION,
    AST_FUNCTION_CALL,
    AST_RETURN,
    AST_CLASS_DECLARATION,
    AST_METHOD_DECLARATION,
    AST_OBJECT_CREATION,
    AST_MEMBER_ACCESS,
    AST_MEMBER_ASSIGNMENT,
    AST_METHOD_CALL,
    AST_IMPORT,
    AST_EXPORT,
    AST_ASK
} ASTNodeType;

#define AST_FLAG_NOSELF 1

typedef struct ASTNode {
    ASTNodeType type;
    unsigned int flags;
    size_t line;
    size_t column;
    char *value;
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *next;
    struct ASTNode *else_branch;
} ASTNode;

ASTNode *ast_create(ASTNodeType type, const char *value);
void ast_free(ASTNode *node);
void ast_print(const ASTNode *node, int depth);

#endif
