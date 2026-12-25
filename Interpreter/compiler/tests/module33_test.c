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
        "remember number as 1\n"
        "while number less than 5 do\n"
        "    show call square with number\n"
        "    remember number as number + 1\n"
        "end\n"
        "show \"While function test finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 33 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
