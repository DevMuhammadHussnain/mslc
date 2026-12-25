#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called find_number\n"
        "    receive number\n"
        "    while number less than 10 do\n"
        "        if number is 5 then\n"
        "            return number\n"
        "        end\n"
        "        remember number as number + 1\n"
        "    end\n"
        "    return 0\n"
        "end\n"
        "\n"
        "show call find_number with 1\n"
        "show \"Module 34 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 34 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
