#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_perfect_cube with 0\n"
        "show call is_perfect_cube with 1\n"
        "show call is_perfect_cube with 8\n"
        "show call is_perfect_cube with 27\n"
        "show call is_perfect_cube with 64\n"
        "show call is_perfect_cube with 125\n"
        "show call is_perfect_cube with -8\n"
        "show call is_perfect_cube with -27\n"
        "show call is_perfect_cube with 10\n"
        "show call is_perfect_cube with 1000\n"
        "show \"Module 89 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 89: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
