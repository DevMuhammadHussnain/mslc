#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call isqrt with 0\n"
        "show call isqrt with 1\n"
        "show call isqrt with 4\n"
        "show call isqrt with 10\n"
        "show call isqrt with 25\n"
        "show call isqrt with 30\n"
        "show call isqrt with 100\n"
        "show call isqrt with 144\n"
        "show call isqrt with 999\n"
        "show call isqrt with 10000\n"
        "show \"Module 96 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 96: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
