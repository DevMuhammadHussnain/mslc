#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call gcd_list with 12, 18, 24\n"
        "show call gcd_list with 15, 25, 35\n"
        "show call gcd_list with 7, 14, 21, 28\n"
        "show call gcd_list with 8, 16, 32\n"
        "show call gcd_list with 5, 10\n"
        "show call gcd_list with 0, 12, 24\n"
        "show call gcd_list with -12, 18, -24\n"
        "show \"Module 82 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 82: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
