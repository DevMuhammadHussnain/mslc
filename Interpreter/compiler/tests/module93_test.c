#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_power_of_eight with 1\n"
        "show call is_power_of_eight with 8\n"
        "show call is_power_of_eight with 64\n"
        "show call is_power_of_eight with 512\n"
        "show call is_power_of_eight with 4096\n"
        "show call is_power_of_eight with 32768\n"
        "show call is_power_of_eight with 16\n"
        "show call is_power_of_eight with 0\n"
        "show call is_power_of_eight with -8\n"
        "show call is_power_of_eight with 262144\n"
        "show \"Module 93 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 93: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
