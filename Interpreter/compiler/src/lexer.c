
#include "lexer.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *word;
    TokenType type;
} Keyword;

static const Keyword keywords[] = {
    {"import", TOKEN_IMPORT},
    {"export", TOKEN_EXPORT},
    {"remember", TOKEN_REMEMBER},
    {"as", TOKEN_AS},
    {"show", TOKEN_SHOW},
    {"if", TOKEN_IF},
    {"is", TOKEN_IS},
    {"greater", TOKEN_GREATER},
    {"less", TOKEN_LESS},
    {"than", TOKEN_THAN},
    {"then", TOKEN_THEN},
    {"otherwise", TOKEN_OTHERWISE},
    {"end", TOKEN_END},
    {"repeat", TOKEN_REPEAT},
    {"while", TOKEN_WHILE},
    {"do", TOKEN_DO},
    {"times", TOKEN_TIMES},
    {"break", TOKEN_BREAK},
    {"continue", TOKEN_CONTINUE},
    {"create", TOKEN_CREATE},
    {"a", TOKEN_A},
    {"function", TOKEN_FUNCTION},
    {"called", TOKEN_CALLED},
    {"receive", TOKEN_RECEIVE},
    {"joined", TOKEN_JOINED},
    {"with", TOKEN_WITH},
    {"ask", TOKEN_ASK},
    {"call", TOKEN_CALL},
    {"return", TOKEN_RETURN},
    {"class", TOKEN_CLASS},
    {"constructor", TOKEN_CONSTRUCTOR},
    {"an", TOKEN_A},
    {"action", TOKEN_ACTION},
    {"object", TOKEN_OBJECT},
    {"from", TOKEN_FROM},
    {"set", TOKEN_SET},
    {"to", TOKEN_TO},
    {"tell", TOKEN_TELL},
    {"true", TOKEN_TRUE},
    {"false", TOKEN_FALSE},
    {"and", TOKEN_AND},
    {"or", TOKEN_OR},
    {"not", TOKEN_NOT},
    {"plus", TOKEN_PLUS},
    {"minus", TOKEN_MINUS},
    {"multiply", TOKEN_STAR},
    {"divide", TOKEN_SLASH},
    {"modulo", TOKEN_PERCENT}
};

#define KEYWORD_COUNT (sizeof(keywords) / sizeof(keywords[0]))

static char peek(const Lexer *lexer) {
    return lexer->source[lexer->position];
}

static char peek_next(const Lexer *lexer) {
    if (peek(lexer) == '\0')
        return '\0';

    return lexer->source[lexer->position + 1];
}

static char advance(Lexer *lexer) {
    char c = peek(lexer);

    if (c == '\0')
        return '\0';

    lexer->position++;

    if (c == '\n') {
        lexer->line++;
        lexer->column = 1;
    } else {
        lexer->column++;
    }

    return c;
}

static int at_end(const Lexer *lexer) {
    return peek(lexer) == '\0';
}

static char *copy_text(
    const char *source,
    size_t start,
    size_t end
) {
    size_t length = end - start;

    char *result = malloc(length + 1);

    if (result == NULL)
        return NULL;

    memcpy(result, source + start, length);
    result[length] = '\0';

    return result;
}

static Token make_token(
    Lexer *lexer,
    TokenType type,
    size_t start,
    size_t line,
    size_t column
) {
    Token token;

    token.type = type;
    token.lexeme = copy_text(
        lexer->source, start, lexer->position
    );
    token.line = line;
    token.column = column;

    if (token.lexeme == NULL)
        token.type = TOKEN_ERROR;

    return token;
}

static Token make_error(
    Lexer *lexer,
    size_t start,
    size_t line,
    size_t column,
    const char *message
) {
    Token token = make_token(
        lexer, TOKEN_ERROR, start, line, column
    );

    if (token.lexeme != NULL) {
        free(token.lexeme);

        token.lexeme = malloc(strlen(message) + 1);

        if (token.lexeme != NULL)
            strcpy(token.lexeme, message);
    }

    return token;
}

static int identifier_start(char c) {
    return isalpha((unsigned char)c) || c == '_';
}

static int identifier_part(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

static TokenType find_keyword(
    const char *text,
    size_t length
) {
    size_t i;

    for (i = 0; i < KEYWORD_COUNT; i++) {
        if (strlen(keywords[i].word) != length)
            continue;

        size_t j;

        for (j = 0; j < length; j++) {
            if (tolower((unsigned char)text[j]) !=
                keywords[i].word[j])
                break;
        }

        if (j == length)
            return keywords[i].type;
    }

    return TOKEN_IDENTIFIER;
}

void lexer_init(Lexer *lexer, const char *source) {
    lexer->source = source;
    lexer->position = 0;
    lexer->line = 1;
    lexer->column = 1;
}

static void skip_spaces_and_comments(Lexer *lexer) {
    for (;;) {
        char c = peek(lexer);

        if (c == ' ' || c == '\t' || c == '\r') {
            advance(lexer);
        } else if (c == '#') {
            while (!at_end(lexer) && peek(lexer) != '\n')
                advance(lexer);
        } else {
            break;
        }
    }
}

Token lexer_next(Lexer *lexer) {
    skip_spaces_and_comments(lexer);

    size_t start = lexer->position;
    size_t line = lexer->line;
    size_t column = lexer->column;

    if (at_end(lexer)) {
        return make_token(
            lexer, TOKEN_EOF, start, line, column
        );
    }

    char c = advance(lexer);

    if (c == '\n') {
        return make_token(
            lexer, TOKEN_NEWLINE, start, line, column
        );
    }

    /* Identifiers and keywords */

    if (identifier_start(c)) {
        while (identifier_part(peek(lexer)))
            advance(lexer);

        size_t length = lexer->position - start;

        TokenType type = find_keyword(
            lexer->source + start, length
        );

        return make_token(
            lexer, type, start, line, column
        );
    }

    /* Numbers */

    if (isdigit((unsigned char)c)) {
        while (isdigit((unsigned char)peek(lexer)))
            advance(lexer);

        if (peek(lexer) == '.' &&
            isdigit((unsigned char)peek_next(lexer))) {

            advance(lexer);

            while (isdigit((unsigned char)peek(lexer)))
                advance(lexer);
        }

        return make_token(
            lexer, TOKEN_NUMBER, start, line, column
        );
    }

    if (c == '@')
        return make_token(lexer, TOKEN_AT, start, line, column);

    if (c == '\'' && peek(lexer) == 's' &&
        !identifier_part(peek_next(lexer))) {
        advance(lexer);
        return make_token(lexer, TOKEN_POSSESSIVE, start, line, column);
    }

    /* Strings */

    if (c == '"' || c == '\'') {
        char quote = c;

        while (!at_end(lexer) && peek(lexer) != quote) {
            if (peek(lexer) == '\n') {
                return make_error(
                    lexer, start, line, column,
                    "Unterminated string"
                );
            }

            if (peek(lexer) == '\\') {
                advance(lexer);

                if (at_end(lexer))
                    break;

                advance(lexer);
            } else {
                advance(lexer);
            }
        }

        if (at_end(lexer)) {
            return make_error(
                lexer, start, line, column,
                "Unterminated string"
            );
        }

        advance(lexer);

        return make_token(
            lexer, TOKEN_STRING, start, line, column
        );
    }

    /* Operators and punctuation */

    switch (c) {
        case '+':
            return make_token(lexer, TOKEN_PLUS, start, line, column);

        case '-':
            return make_token(lexer, TOKEN_MINUS, start, line, column);

        case '^':
            return make_token(lexer, TOKEN_CARET, start, line, column);

        case '*':
            return make_token(lexer, TOKEN_STAR, start, line, column);

        case '/':
            return make_token(lexer, TOKEN_SLASH, start, line, column);

        case '%':
            return make_token(lexer, TOKEN_PERCENT, start, line, column);

        case '=':
            if (peek(lexer) == '=') {
                advance(lexer);
                return make_token(lexer, TOKEN_EQUAL, start, line, column);
            }
            return make_token(lexer, TOKEN_ASSIGN, start, line, column);

        case '!':
            if (peek(lexer) == '=') {
                advance(lexer);
                return make_token(lexer, TOKEN_NOT_EQUAL, start, line, column);
            }
            break;

        case '>':
            if (peek(lexer) == '=') {
                advance(lexer);
                return make_token(lexer, TOKEN_GREATER_EQUAL, start, line, column);
            }
            return make_token(lexer, TOKEN_GREATER, start, line, column);

        case '<':
            if (peek(lexer) == '=') {
                advance(lexer);
                return make_token(lexer, TOKEN_LESS_EQUAL, start, line, column);
            }
            return make_token(lexer, TOKEN_LESS, start, line, column);

        case '(':
            return make_token(lexer, TOKEN_LEFT_PAREN, start, line, column);

        case ')':
            return make_token(lexer, TOKEN_RIGHT_PAREN, start, line, column);

        case '{':
            return make_token(lexer, TOKEN_LEFT_BRACE, start, line, column);

        case '}':
            return make_token(lexer, TOKEN_RIGHT_BRACE, start, line, column);

        case '[':
            return make_token(lexer, TOKEN_LEFT_BRACKET, start, line, column);

        case ']':
            return make_token(lexer, TOKEN_RIGHT_BRACKET, start, line, column);

        case ',':
            return make_token(lexer, TOKEN_COMMA, start, line, column);

        case '.':
            return make_token(lexer, TOKEN_DOT, start, line, column);

        case ':':
            return make_token(lexer, TOKEN_COLON, start, line, column);
    }

    return make_error(
        lexer, start, line, column,
        "Unexpected character"
    );
}

void token_free(Token *token) {
    free(token->lexeme);
    token->lexeme = NULL;
}

const char *token_type_name(TokenType type) {
    static const char *names[] = {
        "EOF", "ERROR", "IDENTIFIER", "STRING",
        "NUMBER", "NEWLINE",

        "REMEMBER", "AS", "SHOW",
        "IF", "IS", "GREATER", "LESS", "THAN",
        "THEN", "OTHERWISE", "END",
        "REPEAT", "WHILE", "DO", "TIMES", "BREAK", "CONTINUE",
        "CREATE", "A", "FUNCTION", "CALLED",
        "RECEIVE", "JOINED", "WITH", "CALL", "RETURN",
        "CLASS", "ACTION", "OBJECT", "FROM",
        "SET", "TO", "TELL",
        "TRUE", "FALSE", "AND", "OR", "NOT",

        "PLUS", "MINUS", "STAR", "SLASH", "PERCENT", "CARET",
        "EQUAL", "NOT_EQUAL", "ASSIGN",
        "GREATER_EQUAL", "LESS_EQUAL",

        "LEFT_PAREN", "RIGHT_PAREN",
        "LEFT_BRACE", "RIGHT_BRACE",
        "LEFT_BRACKET", "RIGHT_BRACKET",
        "COMMA", "DOT", "COLON", "IMPORT", "EXPORT", "ASK",
        "CONSTRUCTOR", "AT", "POSSESSIVE"
    };

    size_t count = sizeof(names) / sizeof(names[0]);

    if ((size_t)type >= count)
        return "UNKNOWN";

    return names[type];
}
