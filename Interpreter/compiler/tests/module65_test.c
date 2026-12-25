#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call atan with 0\n"
        "show call atan with 1\n"
        "show call atan with -1\n"
        "show call atan with 100\n"
        "show \"Module 65 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 65: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
