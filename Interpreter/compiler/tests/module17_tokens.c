#include "lexer.h"
#include <stdio.h>

int main(void)
{
    const char *source =
        "remember first, second, third as call calculate with 10, 5\n";

    Lexer lexer;
    lexer_init(&lexer, source);

    for (;;) {
        Token token = lexer_next(&lexer);

        printf("Token type: %d | Lexeme: %s\n",
               (int)token.type,
               token.lexeme ? token.lexeme : "(null)");

        int done = token.type == TOKEN_EOF ||
                   token.type == TOKEN_ERROR;

        token_free(&token);

        if (done) break;
    }

    return 0;
}
