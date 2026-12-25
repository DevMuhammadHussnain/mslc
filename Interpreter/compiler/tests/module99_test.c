#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_fibonacci with 0\n"
        "show call is_fibonacci with 1\n"
        "show call is_fibonacci with 2\n"
        "show call is_fibonacci with 3\n"
        "show call is_fibonacci with 5\n"
        "show call is_fibonacci with 8\n"
        "show call is_fibonacci with 13\n"
        "show call is_fibonacci with 21\n"
        "show call is_fibonacci with 10\n"
        "show call is_fibonacci with 12\n"
        "show call is_fibonacci with 100\n"
        "show \"Module 99 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 99: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
