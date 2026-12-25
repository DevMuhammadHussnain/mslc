#ifndef ML_PARSER_H
#define ML_PARSER_H

#include "lexer.h"
#include "ast.h"

typedef struct {
    Lexer lexer;
    Token current;
    int has_current;
    int failed;
    int parsing_repeat_count;
    const char *source_name;
} Parser;

void parser_init(Parser *parser, const char *source);
void parser_set_source_name(Parser *parser, const char *source_name);
ASTNode *parser_parse(Parser *parser);
void parser_destroy(Parser *parser);

#endif
