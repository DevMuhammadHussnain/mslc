#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call icbrt with 0\n"
        "show call icbrt with 1\n"
        "show call icbrt with 8\n"
        "show call icbrt with 10\n"
        "show call icbrt with 27\n"
        "show call icbrt with 30\n"
        "show call icbrt with 64\n"
        "show call icbrt with 100\n"
        "show call icbrt with -8\n"
        "show call icbrt with -30\n"
        "show call icbrt with -64\n"
        "show \"Module 97 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 97: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
