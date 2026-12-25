#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called calculate\n"
        "    receive x, y\n"
        "    return x plus y, x * y\n"
        "end\n"
        "\n"
        "remember first, second, third as call calculate with 10, 5\n"
        "\n"
        "show first\n";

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

    printf("ML Return Count Validation Test:\n");

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    
if (success) {
    fprintf(stderr, "Module 17: expected return-count rejection, but execution succeeded.\n");
    return 1;
}

printf("Module 17: expected return-count rejection passed.\n");
return 0;
}
