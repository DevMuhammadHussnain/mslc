#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called is_even\n"
        "    receive number\n"
        "    if number modulo 2 is 0 then\n"
        "        return true\n"
        "    otherwise\n"
        "        return false\n"
        "    end\n"
        "end\n"
        "\n"
        "if call is_even with 4 then\n"
        "    show \"4 is even\"\n"
        "end\n"
        "\n"
        "if call is_even with 7 then\n"
        "    show \"7 is even\"\n"
        "otherwise\n"
        "    show \"7 is odd\"\n"
        "end\n"
        "\n"
        "show \"Module 41 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 41 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
