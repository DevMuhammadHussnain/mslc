#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called check_age\n"
        "    receive age\n"
        "    if age greater than 17 then\n"
        "        return \"Adult\"\n"
        "    otherwise\n"
        "        return \"Minor\"\n"
        "    end\n"
        "end\n"
        "\n"
        "remember first as call check_age with 20\n"
        "remember second as call check_age with 15\n"
        "\n"
        "show first\n"
        "show second\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);
    parser_destroy(&parser);

    if (program == NULL) {
        fprintf(stderr, "Could not parse ML program.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    printf("ML Conditional Return Test:\n");

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
