#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember outer as 0\n"
        "\n"
        "repeat 2 times\n"
        "    remember outer as outer + 1\n"
        "    show outer\n"
        "\n"
        "    remember inner as 0\n"
        "    repeat 5 times\n"
        "        remember inner as inner + 1\n"
        "\n"
        "        if inner is 2 then\n"
        "            continue\n"
        "        end\n"
        "\n"
        "        if inner is 4 then\n"
        "            break\n"
        "        end\n"
        "\n"
        "        show inner\n"
        "    end\n"
        "\n"
        "    show \"Outer loop continues\"\n"
        "end\n"
        "\n"
        "show \"Nested control flow finished\"\n";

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

    printf("ML Nested Break and Continue Test:\n");

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
