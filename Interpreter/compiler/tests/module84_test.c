#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_power_of_two with 1\n"
        "show call is_power_of_two with 2\n"
        "show call is_power_of_two with 4\n"
        "show call is_power_of_two with 8\n"
        "show call is_power_of_two with 16\n"
        "show call is_power_of_two with 32\n"
        "show call is_power_of_two with 12\n"
        "show call is_power_of_two with 0\n"
        "show call is_power_of_two with -8\n"
        "show call is_power_of_two with 1024\n"
        "show \"Module 84 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 84: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
