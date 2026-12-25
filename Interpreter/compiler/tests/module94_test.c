#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_power_of_nine with 1\n"
        "show call is_power_of_nine with 9\n"
        "show call is_power_of_nine with 81\n"
        "show call is_power_of_nine with 729\n"
        "show call is_power_of_nine with 6561\n"
        "show call is_power_of_nine with 59049\n"
        "show call is_power_of_nine with 18\n"
        "show call is_power_of_nine with 0\n"
        "show call is_power_of_nine with -9\n"
        "show call is_power_of_nine with 531441\n"
        "show \"Module 94 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 94: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
