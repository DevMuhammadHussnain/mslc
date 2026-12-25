#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_triangular with 0\n"
        "show call is_triangular with 1\n"
        "show call is_triangular with 3\n"
        "show call is_triangular with 6\n"
        "show call is_triangular with 10\n"
        "show call is_triangular with 15\n"
        "show call is_triangular with 21\n"
        "show call is_triangular with 8\n"
        "show call is_triangular with 12\n"
        "show call is_triangular with 20\n"
        "show \"Module 98 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 98: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
