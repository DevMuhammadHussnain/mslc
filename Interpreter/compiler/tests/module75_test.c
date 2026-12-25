#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_perfect with 6\n"
        "show call is_perfect with 28\n"
        "show call is_perfect with 496\n"
        "show call is_perfect with 12\n"
        "show call is_perfect with 7\n"
        "show call is_perfect with 1\n"
        "show call is_perfect with 0\n"
        "show call is_perfect with -6\n"
        "show \"Module 75 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 75: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
