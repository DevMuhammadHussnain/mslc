#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_power_of_seven with 1\n"
        "show call is_power_of_seven with 7\n"
        "show call is_power_of_seven with 49\n"
        "show call is_power_of_seven with 343\n"
        "show call is_power_of_seven with 2401\n"
        "show call is_power_of_seven with 16807\n"
        "show call is_power_of_seven with 14\n"
        "show call is_power_of_seven with 0\n"
        "show call is_power_of_seven with -7\n"
        "show call is_power_of_seven with 117649\n"
        "show \"Module 92 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 92: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
