#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called get_message\n"
        "    receive number\n"
        "    if number is 1 then\n"
        "        return \"Hello Muhammad\"\n"
        "    otherwise\n"
        "        return \"Welcome to ML\"\n"
        "    end\n"
        "end\n"
        "\n"
        "show call get_message with 1\n"
        "show call get_message with 2\n"
        "show \"Module 42 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 42 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
