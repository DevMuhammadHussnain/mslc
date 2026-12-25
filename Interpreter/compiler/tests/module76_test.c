#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call sum_of_digits with 123\n"
        "show call sum_of_digits with 456\n"
        "show call sum_of_digits with 999\n"
        "show call sum_of_digits with 1000\n"
        "show call sum_of_digits with 0\n"
        "show call sum_of_digits with -123\n"
        "show call sum_of_digits with 98765\n"
        "show \"Module 76 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 76: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
