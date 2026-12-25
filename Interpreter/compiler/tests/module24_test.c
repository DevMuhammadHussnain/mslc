#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember number as 0\n"
        "\n"
        "repeat 5 times\n"
        "    remember number as number + 1\n"
        "\n"
        "    if number is 3 then\n"
        "        continue\n"
        "    end\n"
        "\n"
        "    show number\n"
        "end\n"
        "\n"
        "show \"Loop finished\"\n";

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

    printf("ML Continue Statement Test:\n");

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
