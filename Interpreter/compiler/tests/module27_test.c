#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember number as 1\n"
        "while number less than 6 do\n"
        "    show number\n"
        "    remember number as number + 1\n"
        "end\n"
        "show \"While loop finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 27 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    if (!success) {
        fprintf(stderr, "Module 27 execution failed.\n");
        return 1;
    }

    return 0;
}
