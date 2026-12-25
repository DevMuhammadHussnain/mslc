#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call fibonacci with 0\n"
        "show call fibonacci with 1\n"
        "show call fibonacci with 2\n"
        "show call fibonacci with 5\n"
        "show call fibonacci with 7\n"
        "show call fibonacci with 10\n"
        "show call fibonacci with 15\n"
        "show call fibonacci with 20\n"
        "show call fibonacci with 78\n"
        "show \"Module 81 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 81: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
