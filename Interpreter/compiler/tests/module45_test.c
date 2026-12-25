#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called classify\n"
        "    receive number\n"
        "    if number greater than 0 then\n"
        "        return \"Positive\", true\n"
        "    otherwise\n"
        "        return \"Zero\", false\n"
        "    end\n"
        "end\n"
        "\n"
        "remember first, second as call classify with 10\n"
        "show first\n"
        "show second\n"
        "\n"
        "remember first, second as call classify with 0\n"
        "show first\n"
        "show second\n"
        "show \"Module 45 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 45 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
