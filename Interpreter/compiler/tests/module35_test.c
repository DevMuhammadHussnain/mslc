#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called double_number\n"
        "    receive number\n"
        "    return number * 2\n"
        "end\n"
        "\n"
        "remember number as 1\n"
        "while number less than 6 do\n"
        "    show call double_number with number\n"
        "    remember number as number + 1\n"
        "end\n"
        "show \"Module 35 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 35 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
