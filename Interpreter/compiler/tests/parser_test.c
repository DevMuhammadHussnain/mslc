#include "parser.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember x as 10\n"
        "remember y as 5\n"
        "remember result as x + y * 2\n"
        "show result\n"
        "remember answer as (10 + 5) * 2\n"
        "show answer\n";

    Parser parser;

    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        printf("Parsing failed.\n");
        parser_destroy(&parser);
        return 1;
    }

    printf("ML arithmetic AST:\n\n");

    ast_print(program, 0);

    ast_free(program);
    parser_destroy(&parser);

    return 0;
}
