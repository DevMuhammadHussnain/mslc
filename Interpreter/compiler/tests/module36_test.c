#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called square\n"
        "    receive number\n"
        "    return number * number\n"
        "end\n"
        "\n"
        "create a function called calculate\n"
        "    receive number\n"
        "    return call square with number + 1\n"
        "end\n"
        "\n"
        "show call calculate with 4\n"
        "show call calculate with 9\n"
        "show \"Module 36 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 36 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
