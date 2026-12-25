#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called factorial\n"
        "    receive number\n"
        "    if number is 0 then\n"
        "        return 1\n"
        "    end\n"
        "    return number * call factorial with number - 1\n"
        "end\n"
        "\n"
        "remember number as 1\n"
        "while number less than 6 do\n"
        "    show call factorial with number\n"
        "    remember number as number + 1\n"
        "end\n"
        "\n"
        "show \"Module 40 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 40 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
