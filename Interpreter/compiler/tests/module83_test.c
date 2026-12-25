#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call lcm_list with 4, 6, 8\n"
        "show call lcm_list with 3, 5, 10\n"
        "show call lcm_list with 2, 3, 4\n"
        "show call lcm_list with 5, 10, 15\n"
        "show call lcm_list with 7, 14, 21\n"
        "show call lcm_list with 0, 12, 24\n"
        "show call lcm_list with -4, 6, -8\n"
        "show \"Module 83 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 83: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
