#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_perfect_square with 0\n"
        "show call is_perfect_square with 1\n"
        "show call is_perfect_square with 4\n"
        "show call is_perfect_square with 9\n"
        "show call is_perfect_square with 16\n"
        "show call is_perfect_square with 25\n"
        "show call is_perfect_square with 10\n"
        "show call is_perfect_square with 15\n"
        "show call is_perfect_square with -4\n"
        "show call is_perfect_square with 10000\n"
        "show \"Module 88 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 88: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
