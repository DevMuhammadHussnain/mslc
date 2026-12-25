#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called age_group\n"
        "    receive age\n"
        "    if age less than 13 then\n"
        "        return \"Child\"\n"
        "    otherwise\n"
        "        if age less than 18 then\n"
        "            return \"Teenager\"\n"
        "        otherwise\n"
        "            return \"Adult\"\n"
        "        end\n"
        "    end\n"
        "end\n"
        "\n"
        "remember first as call age_group with 10\n"
        "remember second as call age_group with 15\n"
        "remember third as call age_group with 20\n"
        "\n"
        "show first\n"
        "show second\n"
        "show third\n";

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

    printf("ML Nested Conditional Return Test:\n");

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
