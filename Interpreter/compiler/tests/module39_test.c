#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called add_numbers\n"
        "    receive first, second\n"
        "    return first + second\n"
        "end\n"
        "\n"
        "create a function called calculate\n"
        "    receive number\n"
        "    return call add_numbers with number, 10\n"
        "end\n"
        "\n"
        "show call calculate with 5\n"
        "show call calculate with 20\n"
        "show call calculate with 35\n"
        "show \"Module 39 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 39 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
