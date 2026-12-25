#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_prime with 2\n"
        "show call is_prime with 3\n"
        "show call is_prime with 7\n"
        "show call is_prime with 11\n"
        "show call is_prime with 1\n"
        "show call is_prime with 0\n"
        "show call is_prime with -5\n"
        "show call is_prime with 9\n"
        "show call is_prime with 15\n"
        "show call is_prime with 17\n"
        "show \"Module 73 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 73: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
