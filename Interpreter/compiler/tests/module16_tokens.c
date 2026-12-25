#include "lexer.h"
#include <stdio.h>

int main(void)
{
    const char *source =
        "create a function called calculate\n"
        "    receive x, y\n"
        "    return x plus y, x times y\n"
        "end\n"
        "remember sum, product as call calculate with 10, 5\n"
        "show sum\n"
        "show product\n";

    Lexer lexer;
    lexer_init(&lexer, source);

    for (;;) {
        Token token = lexer_next(&lexer);
        printf("Token: %-20s Lexeme: %s\n",
               token_type_name(token.type),
               token.lexeme ? token.lexeme : "(null)");

        int finished = token.type == TOKEN_EOF ||
                       token.type == TOKEN_ERROR;

        token_free(&token);

        if (finished)
            break;
    }

    return 0;
}
