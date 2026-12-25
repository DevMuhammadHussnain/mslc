#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call count_digits with 12345\n"
        "show call count_digits with 1000\n"
        "show call count_digits with 7\n"
        "show call count_digits with 0\n"
        "show call count_digits with -9876\n"
        "show call count_digits with 999999999\n"
        "show call count_digits with -1\n"
        "show \"Module 79 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 79: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
