#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call gcd with 12, 8\n"
        "show call gcd with 48, 18\n"
        "show call gcd with 7, 3\n"
        "show call gcd with 20, 10\n"
        "show call gcd with 0, 5\n"
        "show call gcd with -12, 8\n"
        "show \"Module 71 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 71: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
