#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_power_of_six with 1\n"
        "show call is_power_of_six with 6\n"
        "show call is_power_of_six with 36\n"
        "show call is_power_of_six with 216\n"
        "show call is_power_of_six with 1296\n"
        "show call is_power_of_six with 7776\n"
        "show call is_power_of_six with 12\n"
        "show call is_power_of_six with 0\n"
        "show call is_power_of_six with -6\n"
        "show call is_power_of_six with 46656\n"
        "show \"Module 91 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 91: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
