#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember outer as 1\n"
        "while outer less than 3 do\n"
        "    remember inner as 0\n"
        "    while inner less than 4 do\n"
        "        remember inner as inner + 1\n"
        "        if inner is 2 then\n"
        "            continue\n"
        "        end\n"
        "        show inner\n"
        "    end\n"
        "    show outer\n"
        "    remember outer as outer + 1\n"
        "end\n"
        "show \"Nested continue test finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 32 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
