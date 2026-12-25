#include "interpreter.h"
#include "parser.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "create a class called Counter\n"
        "    remember value as 0\n"
        "    action increase\n"
        "        set this.value to this.value plus 1\n"
        "    end\n"
        "    action add\n"
        "        receive amount\n"
        "        set this.value to this.value plus amount\n"
        "    end\n"
        "    action currentValue\n"
        "        return this.value\n"
        "    end\n"
        "end\n"
        "\n"
        "create an object from Counter called first\n"
        "create an object from Counter called second\n"
        "tell first to increase\n"
        "tell first to add with 4\n"
        "tell second to add with 2\n"
        "show first.value\n"
        "show second.value\n"
        "remember current as tell first to currentValue\n"
        "show current\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);
    parser_destroy(&parser);
    if (program == NULL) {
        fprintf(stderr, "Module 101: OOP parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);
    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    if (!success) {
        fprintf(stderr, "Module 101: OOP execution failed.\n");
        return 1;
    }

    return 0;
}
