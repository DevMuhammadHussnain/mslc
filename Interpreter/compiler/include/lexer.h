
#ifndef ML_LEXER_H
#define ML_LEXER_H

#include <stddef.h>

typedef enum {
    TOKEN_EOF,
    TOKEN_ERROR,

    TOKEN_IDENTIFIER,
    TOKEN_STRING,
    TOKEN_NUMBER,
    TOKEN_NEWLINE,

    TOKEN_REMEMBER,
    TOKEN_AS,
    TOKEN_SHOW,

    TOKEN_IF,
    TOKEN_IS,
    TOKEN_GREATER,
    TOKEN_LESS,
    TOKEN_THAN,
    TOKEN_THEN,
    TOKEN_OTHERWISE,
    TOKEN_END,

    TOKEN_REPEAT,
    TOKEN_WHILE,
    TOKEN_DO,
    TOKEN_TIMES,
    TOKEN_BREAK,
    TOKEN_CONTINUE,

    TOKEN_CREATE,
    TOKEN_A,
    TOKEN_FUNCTION,
    TOKEN_CALLED,
    TOKEN_RECEIVE,
    TOKEN_JOINED,
    TOKEN_WITH,
    TOKEN_CALL,
    TOKEN_RETURN,

    TOKEN_CLASS,
    TOKEN_ACTION,
    TOKEN_OBJECT,
    TOKEN_FROM,
    TOKEN_SET,
    TOKEN_TO,
    TOKEN_TELL,

    TOKEN_TRUE,
    TOKEN_FALSE,
    TOKEN_AND,
    TOKEN_OR,
    TOKEN_NOT,

    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_PERCENT,
    TOKEN_CARET,

    TOKEN_EQUAL,
    TOKEN_NOT_EQUAL,
    TOKEN_ASSIGN,
    TOKEN_GREATER_EQUAL,
    TOKEN_LESS_EQUAL,

    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN,
    TOKEN_LEFT_BRACE,
    TOKEN_RIGHT_BRACE,
    TOKEN_LEFT_BRACKET,
    TOKEN_RIGHT_BRACKET,

    TOKEN_COMMA,
    TOKEN_DOT,
    TOKEN_COLON,
    TOKEN_IMPORT,
    TOKEN_EXPORT,
    TOKEN_ASK,
    TOKEN_CONSTRUCTOR,
    TOKEN_AT,
    TOKEN_POSSESSIVE

} TokenType;

typedef struct {
    TokenType type;
    char *lexeme;
    size_t line;
    size_t column;
} Token;

typedef struct {
    const char *source;
    size_t position;
    size_t line;
    size_t column;
} Lexer;

void lexer_init(Lexer *lexer, const char *source);

Token lexer_next(Lexer *lexer);

void token_free(Token *token);

const char *token_type_name(TokenType type);

#endif
