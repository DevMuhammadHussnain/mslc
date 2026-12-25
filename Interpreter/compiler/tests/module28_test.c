#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember number as 1\n"
        "while number less than 10 do\n"
        "    if number is 5 then\n"
        "        break\n"
        "    end\n"
        "    show number\n"
        "    remember number as number + 1\n"
        "end\n"
        "show \"Loop stopped successfully\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 28 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
