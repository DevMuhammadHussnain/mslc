#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called get_details\n"
        "    receive number\n"
        "    return number, \"ML Language\", true\n"
        "end\n"
        "\n"
        "remember age, language, active as call get_details with 18\n"
        "show age\n"
        "show language\n"
        "show active\n"
        "show \"Module 43 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 43 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
