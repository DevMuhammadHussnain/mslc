#include "parser.h"

#include <stdio.h>
#include <string.h>

static int check(int condition, const char *message)
{
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", message);
        return 0;
    }

    printf("PASS: %s\n", message);
    return 1;
}

int main(void)
{
    const char *source =
        "from Core.lib import greet as welcome\n"
        "from Core.lib import add\n"
        "from Core.lib import greet, add\n"
        "from Core.lib import *\n"
        "\n"
        "export create a function called greet receive name\n"
        "    show \"Hello \" + name\n"
        "end\n"
        "\n"
        "export remember version as \"1.0\"\n"
        "\n"
        "export create a class called Person\n"
        "    action greet\n"
        "        show \"Hello\"\n"
        "    end\n"
        "end\n";

    Parser parser;
    ASTNode *program;
    ASTNode *node;
    int ok = 1;

    parser_init(&parser, source);
    program = parser_parse(&parser);
    parser_destroy(&parser);

    if (program == NULL) {
        fprintf(stderr, "FAIL: parser rejected module source\n");
        return 1;
    }

    node = program;

    /* Import with alias */
    ok &= check(
        node != NULL &&
        node->type == AST_IMPORT &&
        strcmp(node->value, "Core.lib") == 0 &&
        node->left != NULL &&
        strcmp(node->left->value, "greet") == 0 &&
        node->left->left != NULL &&
        strcmp(node->left->left->value, "welcome") == 0,
        "import with alias"
    );

    /* Single imported name */
    node = node != NULL ? node->next : NULL;

    ok &= check(
        node != NULL &&
        node->type == AST_IMPORT &&
        strcmp(node->value, "Core.lib") == 0 &&
        node->left != NULL &&
        strcmp(node->left->value, "add") == 0,
        "single-name import"
    );

    /* Multiple imported names */
    node = node != NULL ? node->next : NULL;

    ok &= check(
        node != NULL &&
        node->type == AST_IMPORT &&
        node->left != NULL &&
        strcmp(node->left->value, "greet") == 0 &&
        node->left->next != NULL &&
        strcmp(node->left->next->value, "add") == 0,
        "multiple-name import"
    );

    /* Wildcard import */
    node = node != NULL ? node->next : NULL;

    ok &= check(
        node != NULL &&
        node->type == AST_IMPORT &&
        node->left != NULL &&
        strcmp(node->left->value, "*") == 0,
        "wildcard import"
    );

    /* Exported function */
    node = node != NULL ? node->next : NULL;

    ok &= check(
        node != NULL &&
        node->type == AST_EXPORT &&
        node->left != NULL &&
        node->left->type == AST_FUNCTION_DECLARATION &&
        strcmp(node->left->value, "greet") == 0,
        "exported function declaration"
    );

    /* Exported variable */
    node = node != NULL ? node->next : NULL;

    ok &= check(
        node != NULL &&
        node->type == AST_EXPORT &&
        node->left != NULL &&
        node->left->type == AST_VARIABLE_DECLARATION &&
        strcmp(node->left->value, "version") == 0,
        "exported variable declaration"
    );

    /* Exported class */
    node = node != NULL ? node->next : NULL;

    ok &= check(
        node != NULL &&
        node->type == AST_EXPORT &&
        node->left != NULL &&
        node->left->type == AST_CLASS_DECLARATION &&
        strcmp(node->left->value, "Person") == 0,
        "exported class declaration"
    );

    if (ok) {
        printf("\n========== PARSED AST ==========\n");
        ast_print(program, 0);
    }

    ast_free(program);
    return ok ? 0 : 1;
}
