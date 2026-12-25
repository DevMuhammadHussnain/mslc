#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_power_of_base with 8, 2\n"
        "show call is_power_of_base with 27, 3\n"
        "show call is_power_of_base with 125, 5\n"
        "show call is_power_of_base with 81, 3\n"
        "show call is_power_of_base with 12, 2\n"
        "show call is_power_of_base with 1, 7\n"
        "show call is_power_of_base with 16, 2\n"
        "show call is_power_of_base with 0, 5\n"
        "show call is_power_of_base with -8, -2\n"
        "show call is_power_of_base with 64, 4\n"
        "show \"Module 95 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 95: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
