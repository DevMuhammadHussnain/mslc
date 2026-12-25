#include "parser.h"
#include "interpreter.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember outer as 1\n"
        "while outer less than 3 do\n"
        "    remember inner as 1\n"
        "    while inner less than 5 do\n"
        "        if inner is 3 then\n"
        "            break\n"
        "        end\n"
        "        show inner\n"
        "        remember inner as inner + 1\n"
        "    end\n"
        "    show outer\n"
        "    remember outer as outer + 1\n"
        "end\n"
        "show \"Nested break test finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 31 parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    ast_free(program);
    interpreter_destroy(&interpreter);

    return success ? 0 : 1;
}
