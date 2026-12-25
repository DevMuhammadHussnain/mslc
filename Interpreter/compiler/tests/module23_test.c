#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "repeat 5 times\n"
        "    show \"Hello\"\n"
        "    break\n"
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

    printf("ML Break Statement Test:\n");

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
