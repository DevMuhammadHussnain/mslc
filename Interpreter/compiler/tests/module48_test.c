#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show 2 ^ 3\n"
        "show 5 ^ 2\n"
        "show 3 ^ 3\n"
        "show 2 ^ 0\n"
        "show 2 ^ 3 * 2\n"
        "show 2 ^ 3 ^ 2\n"
        "show \"Module 48 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);
    if (program == NULL) {
        fprintf(stderr, "Module 48 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
