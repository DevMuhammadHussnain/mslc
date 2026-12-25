#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_armstrong with 153\n"
        "show call is_armstrong with 370\n"
        "show call is_armstrong with 371\n"
        "show call is_armstrong with 407\n"
        "show call is_armstrong with 123\n"
        "show call is_armstrong with 1\n"
        "show call is_armstrong with 0\n"
        "show call is_armstrong with 9474\n"
        "show \"Module 80 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 80: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
