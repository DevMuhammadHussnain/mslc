#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call reverse_number with 123\n"
        "show call reverse_number with 456\n"
        "show call reverse_number with 1200\n"
        "show call reverse_number with 98765\n"
        "show call reverse_number with 0\n"
        "show call reverse_number with -123\n"
        "show call reverse_number with 1001\n"
        "show \"Module 77 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 77: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
