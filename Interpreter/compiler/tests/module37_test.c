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
        "create a function called double_value\n"
        "    receive number\n"
        "    return number * 2\n"
        "end\n"
        "\n"
        "remember first_value as call add_one with 4\n"
        "remember second_value as call double_value with first_value\n"
        "show second_value\n"
        "\n"
        "remember first_value as call add_one with 9\n"
        "remember second_value as call double_value with first_value\n"
        "show second_value\n"
        "\n"
        "remember first_value as call add_one with 14\n"
        "remember second_value as call double_value with first_value\n"
        "show second_value\n"
        "\n"
        "show \"Module 37 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 37 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
