#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>

int main(void)
{
    const char *source =
        "remember total as 0\n"
        "remember i as 1\n"
        "while i less than 4 do\n"
        "    remember total as total + i\n"
        "    remember i as i + 1\n"
        "end\n"
        "show total\n"
        "\n"
        "if total is 6 then\n"
        "    show \"Conditions passed\"\n"
        "end\n"
        "\n"
        "create a function called factorial\n"
        "    receive number\n"
        "    if number is 0 then\n"
        "        return 1\n"
        "    end\n"
        "    return number * call factorial with number - 1\n"
        "end\n"
        "\n"
        "create a function called calculate\n"
        "    receive x, y\n"
        "    return x plus y, x * y\n"
        "end\n"
        "\n"
        "show call factorial with 5\n"
        "remember sum, product as call calculate with 7, 6\n"
        "show sum\n"
        "show product\n"
        "\n"
        "show call pow with 2, 10\n"
        "show call sqrt with 144\n"
        "show call gcd with 48, 18\n"
        "show call is_prime with 97\n"
        "show call is_triangular with 15\n"
        "show call is_fibonacci with 21\n"
        "show call isqrt with 99\n"
        "show call icbrt with 125\n"
        "show \"MODULE 100 INTEGRATION PASSED\"\n";

    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);
    parser_destroy(&parser);

    if (program == NULL) {
        fprintf(stderr, "Module 100: parsing failed.\n");
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    if (!success) {
        fprintf(stderr, "Module 100: execution failed.\n");
        return 1;
    }

    return 0;
}
