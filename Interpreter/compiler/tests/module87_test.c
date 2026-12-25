#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_power_of with 8, 2\n"
        "show call is_power_of with 27, 3\n"
        "show call is_power_of with 125, 5\n"
        "show call is_power_of with 16, 2\n"
        "show call is_power_of with 12, 2\n"
        "show call is_power_of with 100, 10\n"
        "show call is_power_of with 1, 7\n"
        "show call is_power_of with 0, 5\n"
        "show call is_power_of with -8, -2\n"
        "show call is_power_of with -16, -2\n"
        "show \"Module 87 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 87: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
