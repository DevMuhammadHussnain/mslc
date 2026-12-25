
#include "lexer.h"

#include <stdio.h>

int main(void) {
    const char *program =
        "remember name as \"Muhammad Hussnain\"\n"
        "remember age as 17\n"
        "show name\n";

    Lexer lexer;
    lexer_init(&lexer, program);

    printf("ML Lexer v0.1\n");
    printf("------------------------------\n");

    for (;;) {
        Token token = lexer_next(&lexer);

        printf(
            "%zu:%zu  %-15s %s\n",
            token.line,
            token.column,
            token_type_name(token.type),
            token.lexeme != NULL ? token.lexeme : "(allocation failed)"
        );

        TokenType type = token.type;
        token_free(&token);

        if (type == TOKEN_ERROR) {
            fprintf(stderr, "Lexer failed.\n");
            return 1;
        }

        if (type == TOKEN_EOF)
            break;
    }

    printf("------------------------------\n");
    printf("Lexer finished successfully.\n");

    return 0;
}
