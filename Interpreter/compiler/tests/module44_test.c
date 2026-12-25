#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called calculate\n"
        "    receive number\n"
        "    return number + 10, number * 2, number * number\n"
        "end\n"
        "\n"
        "remember sum, doubled, squared as call calculate with 5\n"
        "show sum\n"
        "show doubled\n"
        "show squared\n"
        "show \"Module 44 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 44 parsing failed.\\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
