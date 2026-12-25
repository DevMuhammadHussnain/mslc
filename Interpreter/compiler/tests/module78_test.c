#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "show call is_palindrome with 121\n"
        "show call is_palindrome with 1331\n"
        "show call is_palindrome with 12321\n"
        "show call is_palindrome with 123\n"
        "show call is_palindrome with 10\n"
        "show call is_palindrome with 0\n"
        "show call is_palindrome with 7\n"
        "show call is_palindrome with 1001\n"
        "show \"Module 78 finished\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 78: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    return success ? 0 : 1;
}
