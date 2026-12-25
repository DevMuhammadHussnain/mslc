#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called add_one\n"
        "    receive number\n"
        "    return number + 1\n"
        "end\n"
        "\n"
        "create a function called calculate\n"
        "    receive number\n"
        "    remember result as call add_one with number\n"
        "    return result * 3\n"
        "end\n"
        "\n"
        "show call calculate with 4\n"
        "show call calculate with 9\n"
        "show \"Module 38 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 38 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
