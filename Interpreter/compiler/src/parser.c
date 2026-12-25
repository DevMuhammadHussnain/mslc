#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

static void parser_diagnostic(Parser *parser, const char *format, ...)
{
    size_t line = parser->current.line ? parser->current.line : 1;
    size_t column = parser->current.column ? parser->current.column : 1;
    const char *source = parser->lexer.source;
    const char *filename = parser->source_name
        ? parser->source_name : "<source>";

    fprintf(stderr, "error: ");

    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    fprintf(stderr, "  --> %s:%zu:%zu\n", filename, line, column);

    if (source == NULL)
        return;

    const char *line_start = source;
    size_t current_line = 1;

    while (current_line < line && *line_start != '\0') {
        if (*line_start == '\n')
            current_line++;
        line_start++;
    }

    if (current_line != line)
        return;

    const char *line_end = line_start;
    while (*line_end != '\0' && *line_end != '\n')
        line_end++;

    fprintf(stderr, "   |\n%4zu | ", line);
    fwrite(line_start, 1, (size_t)(line_end - line_start), stderr);
    fputc('\n', stderr);

    fprintf(stderr, "   | ");
    for (size_t i = 1; i < column; i++)
        fputc(' ', stderr);

    fprintf(stderr, "^\n");
}

static void parser_advance(Parser *parser)
{
    if (parser->has_current) {
        token_free(&parser->current);
    }

    parser->current = lexer_next(&parser->lexer);
    parser->has_current = 1;

    if (parser->current.type == TOKEN_ERROR) {
        parser->failed = 1;
        parser_diagnostic(parser, "Lexer error: %s\n", parser->current.lexeme);
    }
}

static void parser_skip_newlines(Parser *parser)
{
    while (!parser->failed &&
           parser->current.type == TOKEN_NEWLINE) {
        parser_advance(parser);
    }
}

static ASTNode *parser_or(Parser *parser);
static ASTNode *parser_and(Parser *parser);
static ASTNode *parser_comparison(Parser *parser);
static ASTNode *parser_expression(Parser *parser);
static ASTNode *parser_statement(Parser *parser);
static ASTNode *parser_function_declaration(Parser *parser);
static ASTNode *parser_class_declaration(Parser *parser);
static ASTNode *parser_object_creation(Parser *parser);
static ASTNode *parser_method_declaration(Parser *parser);
static ASTNode *parser_method_call(Parser *parser);
static ASTNode *parser_function_call(Parser *parser);
static ASTNode *parser_while_statement(Parser *parser);

static ASTNode *parser_node_create(
    Parser *parser,
    ASTNodeType type,
    const char *value
)
{
    ASTNode *node = ast_create(type, value);

    if (node != NULL) {
        node->line = parser->current.line;
        node->column = parser->current.column;
    }

    return node;
}

static char *parser_decode_string(const char *raw)
{
    size_t length = strlen(raw);
    char *decoded = malloc(length + 1);
    size_t source = 0;
    size_t target = 0;

    if (decoded == NULL)
        return NULL;

    while (source < length) {
        if (raw[source] == '\\' && source + 1 < length) {
            source++;

            switch (raw[source]) {
                case 'n': decoded[target++] = '\n'; break;
                case 't': decoded[target++] = '\t'; break;
                case 'r': decoded[target++] = '\r'; break;
                case '\\': decoded[target++] = '\\'; break;
                case '"': decoded[target++] = '"'; break;
                case '\'': decoded[target++] = '\''; break;
                default:
                    decoded[target++] = '\\';
                    decoded[target++] = raw[source];
                    break;
            }
        } else {
            decoded[target++] = raw[source];
        }

        source++;
    }

    decoded[target] = '\0';
    return decoded;
}

static ASTNode *parser_primary(Parser *parser)
{
    ASTNode *node = NULL;

    if (parser->failed) return NULL;

    switch (parser->current.type) {
        case TOKEN_NUMBER:
            node = parser_node_create(parser, AST_NUMBER, parser->current.lexeme);
            parser_advance(parser);
            break;

        case TOKEN_STRING: {
            size_t length = strlen(parser->current.lexeme);

            if (length < 2) {
                parser_diagnostic(parser, "Parser error: invalid string literal.\n");
                parser->failed = 1;
                return NULL;
            }

            parser->current.lexeme[length - 1] = '\0';
            char *decoded = parser_decode_string(parser->current.lexeme + 1);
            if (decoded == NULL) {
                parser->failed = 1;
                return NULL;
            }
            node = parser_node_create(parser, AST_STRING, decoded);
            free(decoded);
            parser_advance(parser);
            break;
        }

        case TOKEN_ASK: {
            ASTNode *prompt = NULL;
            const char *type = "str";

            parser_advance(parser);

            if (parser->current.type != TOKEN_STRING) {
                parser_diagnostic(parser, "Parser error: ask requires a string prompt.\n");
                parser->failed = 1;
                return NULL;
            }

            size_t length = strlen(parser->current.lexeme);
            if (length < 2) {
                parser_diagnostic(parser, "Parser error: invalid ask prompt.\n");
                parser->failed = 1;
                return NULL;
            }

            parser->current.lexeme[length - 1] = '\0';
            char *decoded_prompt = parser_decode_string(parser->current.lexeme + 1);
            if (decoded_prompt == NULL) {
                parser->failed = 1;
                return NULL;
            }
            prompt = parser_node_create(parser, AST_STRING, decoded_prompt);
            free(decoded_prompt);
            if (prompt == NULL) {
                parser->failed = 1;
                return NULL;
            }

            parser_advance(parser);

            if (parser->current.type == TOKEN_WITH) {
                parser_advance(parser);

                if (parser->current.type != TOKEN_IDENTIFIER) {
                    parser_diagnostic(parser, "Parser error: expected input type after 'with'.\n");
                    parser->failed = 1;
                    ast_free(prompt);
                    return NULL;
                }

                type = parser->current.lexeme;

                if (strcmp(type, "str") != 0 &&
                    strcmp(type, "string") != 0 &&
                    strcmp(type, "int") != 0 &&
                    strcmp(type, "integer") != 0 &&
                    strcmp(type, "long") != 0 &&
                    strcmp(type, "char") != 0 &&
                    strcmp(type, "long") != 0 &&
                    strcmp(type, "char") != 0 &&
                    strcmp(type, "float") != 0 &&
                    strcmp(type, "double") != 0 &&
                    strcmp(type, "bool") != 0 &&
                    strcmp(type, "boolean") != 0) {
                    parser_diagnostic(parser, "Parser error: unsupported ask type '%s'.\n", type);
                    parser->failed = 1;
                    ast_free(prompt);
                    return NULL;
                }

                node = parser_node_create(parser, AST_ASK, type);
                if (node == NULL) {
                    parser->failed = 1;
                    ast_free(prompt);
                    return NULL;
                }

                parser_advance(parser);
            } else {
                node = parser_node_create(parser, AST_ASK, type);
                if (node == NULL) {
                    parser->failed = 1;
                    ast_free(prompt);
                    return NULL;
                }
            }

            node->left = prompt;

            if (parser->current.type == TOKEN_IDENTIFIER &&
                strcmp(parser->current.lexeme, "default") == 0) {
                parser_advance(parser);
                node->right = parser_or(parser);

                if (node->right == NULL) {
                    ast_free(node);
                    return NULL;
                }
            }

            break;
        }

        case TOKEN_TRUE:
        case TOKEN_FALSE:
            node = parser_node_create(parser, AST_BOOLEAN, parser->current.lexeme);
            parser_advance(parser);
            break;

        case TOKEN_IDENTIFIER:
            node = parser_node_create(parser, AST_IDENTIFIER, parser->current.lexeme);
            parser_advance(parser);
            break;

        case TOKEN_CALL:
            node = parser_function_call(parser);
            break;

        case TOKEN_TELL:
            node = parser_method_call(parser);
            break;

        case TOKEN_LEFT_PAREN:
            parser_advance(parser);
            node = parser_or(parser);

            if (node == NULL) return NULL;

            if (parser->current.type != TOKEN_RIGHT_PAREN) {
                parser_diagnostic(parser, "Parser error: expected ')'.\n");
                parser->failed = 1;
                ast_free(node);
                return NULL;
            }

            parser_advance(parser);
            break;

        default:
            parser_diagnostic(parser, "Parser error: expected a value.\n");
            parser->failed = 1;
            return NULL;
    }

    if (node == NULL) parser->failed = 1;

    while (!parser->failed &&
           node != NULL &&
           (parser->current.type == TOKEN_DOT ||
            parser->current.type == TOKEN_POSSESSIVE)) {
        ASTNode *member;

        parser_advance(parser);

        if (parser->current.type != TOKEN_IDENTIFIER) {
            parser_diagnostic(parser, "Parser error: expected member name after access operator.\n");
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }

        member = parser_node_create(parser, AST_MEMBER_ACCESS, parser->current.lexeme);

        if (member == NULL) {
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }

        member->left = node;
        node = member;
        parser_advance(parser);
    }

    return node;
}

/* not has higher precedence than comparisons and and/or. */
static ASTNode *parser_unary(Parser *parser)
{
    if (parser->current.type == TOKEN_PLUS) {
        parser_advance(parser);
        return parser_unary(parser);
    }

    if (parser->current.type == TOKEN_NOT ||
        parser->current.type == TOKEN_MINUS) {

        const char *operator_name =
            parser->current.type == TOKEN_NOT ? "not" : "negate";

        ASTNode *node = parser_node_create(parser, AST_BINARY, operator_name);

        if (node == NULL) {
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        node->right = parser_unary(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        return node;
    }

    return parser_primary(parser);
}

static ASTNode *parser_power(Parser *parser)
{
    ASTNode *left = parser_unary(parser);

    if (!parser->failed && parser->current.type == TOKEN_CARET) {
        ASTNode *node = parser_node_create(parser, AST_BINARY, "^");

        if (node == NULL) {
            ast_free(left);
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        node->left = left;
        node->right = parser_power(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        return node;
    }

    return left;
}

static ASTNode *parser_term(Parser *parser)
{
    ASTNode *left = parser_power(parser);

    while (!parser->failed &&
           (parser->current.type == TOKEN_STAR ||
            (parser->current.type == TOKEN_TIMES &&
             !parser->parsing_repeat_count) ||
            parser->current.type == TOKEN_SLASH ||
            parser->current.type == TOKEN_PERCENT)) {

        const char *operator_name =
            parser->current.type == TOKEN_TIMES
                ? "*" : parser->current.lexeme;

        ASTNode *node = parser_node_create(parser, AST_BINARY, operator_name);

        if (node == NULL) {
            ast_free(left);
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        node->left = left;
        node->right = parser_power(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        left = node;
    }

    return left;
}

static ASTNode *parser_expression(Parser *parser)
{
    ASTNode *left = parser_term(parser);

    while (!parser->failed &&
           (parser->current.type == TOKEN_PLUS ||
            parser->current.type == TOKEN_MINUS)) {

        ASTNode *node = parser_node_create(parser, AST_BINARY, parser->current.lexeme);

        if (node == NULL) {
            ast_free(left);
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        node->left = left;
        node->right = parser_term(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        left = node;
    }

    return left;
}

static ASTNode *parser_comparison(Parser *parser)
{
    ASTNode *left = parser_expression(parser);

    while (!parser->failed) {
        const char *operator_name = NULL;

        switch (parser->current.type) {
            case TOKEN_IS:
            case TOKEN_EQUAL:
                operator_name = "==";
                break;

            case TOKEN_NOT_EQUAL:
                operator_name = "!=";
                break;

            case TOKEN_GREATER:
                operator_name = ">";
                break;

            case TOKEN_LESS:
                operator_name = "<";
                break;

            case TOKEN_GREATER_EQUAL:
                operator_name = ">=";
                break;

            case TOKEN_LESS_EQUAL:
                operator_name = "<=";
                break;

            default:
                break;
        }

        if (operator_name == NULL)
            break;

        ASTNode *node = parser_node_create(parser, AST_BINARY, operator_name);

        if (node == NULL) {
            ast_free(left);
            parser->failed = 1;
            return NULL;
        }

        TokenType operator_type = parser->current.type;
        parser_advance(parser);

        /* Consume the word 'than' in 'greater than' or 'less than'. */
        if (operator_type == TOKEN_GREATER ||
            operator_type == TOKEN_LESS) {

            if (parser->current.type != TOKEN_THAN) {
                parser_diagnostic(parser, "Parser error: expected 'than'.\n");
                parser->failed = 1;
                ast_free(node);
                ast_free(left);
                return NULL;
            }

            parser_advance(parser);
        }

        node->left = left;
        node->right = parser_expression(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        left = node;
    }

    return left;
}

static ASTNode *parser_and(Parser *parser)
{
    ASTNode *left = parser_comparison(parser);

    while (!parser->failed &&
           parser->current.type == TOKEN_AND) {

        ASTNode *node = parser_node_create(parser, AST_BINARY, "and");

        if (node == NULL) {
            ast_free(left);
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        node->left = left;
        node->right = parser_comparison(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        left = node;
    }

    return left;
}

static ASTNode *parser_or(Parser *parser)
{
    ASTNode *left = parser_and(parser);

    while (!parser->failed &&
           parser->current.type == TOKEN_OR) {

        ASTNode *node = parser_node_create(parser, AST_BINARY, "or");

        if (node == NULL) {
            ast_free(left);
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        node->left = left;
        node->right = parser_and(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        left = node;
    }

    return left;
}

static ASTNode *parser_block(
    Parser *parser,
    TokenType stop_one,
    TokenType stop_two
)
{
    ASTNode *head = NULL;
    ASTNode *tail = NULL;

    parser_skip_newlines(parser);

    while (!parser->failed &&
           parser->current.type != TOKEN_EOF &&
           parser->current.type != stop_one &&
           parser->current.type != stop_two) {

        ASTNode *statement = parser_statement(parser);

        if (statement == NULL) {
            ast_free(head);
            return NULL;
        }

        if (head == NULL) head = statement;
        else tail->next = statement;

        tail = statement;

        if (parser->current.type == TOKEN_NEWLINE) {
            parser_skip_newlines(parser);
        } else if (parser->current.type != TOKEN_EOF &&
                   parser->current.type != stop_one &&
                   parser->current.type != stop_two) {
            parser_diagnostic(parser,
                    "Parser error: expected a new line, found token '%s' (type %d).\n",
                    parser->current.lexeme
                        ? parser->current.lexeme : "(null)",
                    (int)parser->current.type);
            parser->failed = 1;
        }
    }

    if (parser->failed) {
        ast_free(head);
        return NULL;
    }

    return head;
}

static ASTNode *parser_if_statement(Parser *parser)
{
    ASTNode *node = parser_node_create(parser, AST_IF, NULL);

    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    parser_advance(parser);

    node->left = parser_or(parser);

    if (node->left == NULL) {
        ast_free(node);
        return NULL;
    }

    if (parser->current.type != TOKEN_THEN) {
        parser_diagnostic(parser, "Parser error: expected 'then'.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);

    if (parser->current.type != TOKEN_NEWLINE) {
        parser_diagnostic(parser, "Parser error: expected a new line after 'then'.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    node->right = parser_block(parser, TOKEN_OTHERWISE, TOKEN_END);

    if (parser->failed) {
        ast_free(node);
        return NULL;
    }

    if (parser->current.type == TOKEN_OTHERWISE) {
        parser_advance(parser);

        if (parser->current.type != TOKEN_NEWLINE) {
            parser_diagnostic(parser,
                    "Parser error: expected a new line after 'otherwise'.\n");
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }

        node->else_branch = parser_block(parser, TOKEN_END, TOKEN_EOF);

        if (parser->failed) {
            ast_free(node);
            return NULL;
        }
    }

    if (parser->current.type != TOKEN_END) {
        parser_diagnostic(parser, "Parser error: expected 'end'.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);
    return node;
}

static ASTNode *parser_repeat_statement(Parser *parser)
{
    ASTNode *node = parser_node_create(parser, AST_REPEAT, NULL);

    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    parser_advance(parser);

    parser->parsing_repeat_count = 1;
    node->left = parser_or(parser);
    parser->parsing_repeat_count = 0;

    if (node->left == NULL) {
        ast_free(node);
        return NULL;
    }

    if (parser->current.type != TOKEN_TIMES) {
        parser_diagnostic(parser, "Parser error: expected 'times'.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);

    if (parser->current.type != TOKEN_NEWLINE) {
        parser_diagnostic(parser, "Parser error: expected a new line after 'times'.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    node->right = parser_block(parser, TOKEN_END, TOKEN_EOF);

    if (parser->failed) {
        ast_free(node);
        return NULL;
    }

    if (parser->current.type != TOKEN_END) {
        parser_diagnostic(parser, "Parser error: expected 'end' for repeat.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);
    return node;
}


static ASTNode *parser_while_statement(Parser *parser)
{
    ASTNode *node = parser_node_create(parser, AST_WHILE, NULL);

    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    parser_advance(parser);

    node->left = parser_or(parser);

    if (node->left == NULL) {
        ast_free(node);
        return NULL;
    }

    if (parser->current.type != TOKEN_DO) {
        parser_diagnostic(parser, "Parser error: expected 'do' after while condition.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);

    if (parser->current.type != TOKEN_NEWLINE) {
        parser_diagnostic(parser, "Parser error: expected a new line after 'do'.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    node->right = parser_block(parser, TOKEN_END, TOKEN_EOF);

    if (parser->failed) {
        ast_free(node);
        return NULL;
    }

    if (parser->current.type != TOKEN_END) {
        parser_diagnostic(parser, "Parser error: expected 'end' for while.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);
    return node;
}

static ASTNode *parser_function_declaration(Parser *parser)
{
    ASTNode *node;
    ASTNode *parameter_tail = NULL;
    int declaration_newline_consumed = 0;

    if (parser->current.type != TOKEN_FUNCTION) {
        parser_diagnostic(parser, "Parser error: expected 'function'.\n");
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_CALLED) {
        parser_diagnostic(parser, "Parser error: expected 'called'.\n");
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_diagnostic(parser, "Parser error: expected function name.\n");
        parser->failed = 1;
        return NULL;
    }

    node = parser_node_create(parser, AST_FUNCTION_DECLARATION, parser->current.lexeme);
    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type == TOKEN_NEWLINE) {
        parser_advance(parser);
        declaration_newline_consumed = 1;
    }

    if (parser->current.type == TOKEN_RECEIVE) {
        parser_advance(parser);

        for (;;) {
            ASTNode *parameter;

            if (parser->current.type != TOKEN_IDENTIFIER &&
                parser->current.type != TOKEN_A) {
                parser_diagnostic(parser,
                        "Parser error: expected parameter name after 'receive' or ','.\n");
                parser->failed = 1;
                ast_free(node);
                return NULL;
            }

            parameter = parser_node_create(parser, AST_IDENTIFIER, parser->current.lexeme);
            if (parameter == NULL) {
                parser->failed = 1;
                ast_free(node);
                return NULL;
            }

            if (node->left == NULL)
                node->left = parameter;
            else
                parameter_tail->next = parameter;

            parameter_tail = parameter;
            parser_advance(parser);

            if (parser->current.type != TOKEN_COMMA)
                break;

            parser_advance(parser);
        }

        if (parser->current.type != TOKEN_NEWLINE) {
            parser_diagnostic(parser,
                    "Parser error: expected a new line after function parameters.\n");
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }
        parser_advance(parser);
    } else if (!declaration_newline_consumed) {
        parser_diagnostic(parser,
                "Parser error: expected a new line after function declaration.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    node->right = parser_block(parser, TOKEN_END, TOKEN_EOF);

    if (parser->failed) {
        ast_free(node);
        return NULL;
    }

    if (parser->current.type != TOKEN_END) {
        parser_diagnostic(parser, "Parser error: expected 'end' for function.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);
    return node;
}

static ASTNode *parser_class_declaration(Parser *parser)
{
    ASTNode *node;

    if (parser->current.type != TOKEN_CLASS) {
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_CALLED) {
        parser_diagnostic(parser, "Parser error: expected 'called' after 'class'.\n");
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_diagnostic(parser, "Parser error: expected class name.\n");
        parser->failed = 1;
        return NULL;
    }

    node = parser_node_create(parser, AST_CLASS_DECLARATION, parser->current.lexeme);
    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_NEWLINE) {
        parser_diagnostic(parser,
                "Parser error: expected a new line after class declaration.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    parser_advance(parser);

    node->right = parser_block(parser, TOKEN_END, TOKEN_EOF);
    if (parser->failed || parser->current.type != TOKEN_END) {
        if (!parser->failed)
            parser_diagnostic(parser, "Parser error: expected 'end' for class.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);
    return node;
}

static ASTNode *parser_object_creation(Parser *parser)
{
    ASTNode *node;

    if (parser->current.type != TOKEN_OBJECT) {
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_FROM) {
        parser_diagnostic(parser, "Parser error: expected 'from' after 'object'.\n");
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_diagnostic(parser, "Parser error: expected class name after 'from'.\n");
        parser->failed = 1;
        return NULL;
    }

    node = parser_node_create(parser, AST_OBJECT_CREATION, NULL);
    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    node->left = parser_node_create(parser, AST_IDENTIFIER, parser->current.lexeme);
    if (node->left == NULL) {
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type == TOKEN_WITH) {
        ASTNode *tail = NULL;
        parser_advance(parser);

        for (;;) {
            ASTNode *argument = parser_or(parser);
            if (argument == NULL) {
                ast_free(node);
                return NULL;
            }
            if (node->right == NULL)
                node->right = argument;
            else
                tail->next = argument;
            tail = argument;

            if (parser->current.type != TOKEN_COMMA)
                break;
            parser_advance(parser);
        }
    }

    if (parser->current.type != TOKEN_CALLED) {
        parser_diagnostic(parser, "Parser error: expected 'called' before object name.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_diagnostic(parser, "Parser error: expected object name.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    node->value = malloc(strlen(parser->current.lexeme) + 1);
    if (node->value == NULL) {
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    strcpy(node->value, parser->current.lexeme);
    parser_advance(parser);
    return node;
}

static ASTNode *parser_method_declaration(Parser *parser)
{
    ASTNode *node;
    ASTNode *parameter_tail = NULL;

    int is_constructor = parser->current.type == TOKEN_CONSTRUCTOR;
    parser_advance(parser);

    if (is_constructor) {
        node = parser_node_create(parser, AST_METHOD_DECLARATION, "constructor");
    } else {
        if (parser->current.type != TOKEN_IDENTIFIER) {
            parser_diagnostic(parser, "Parser error: expected method name after 'action'.\n");
            parser->failed = 1;
            return NULL;
        }
        node = parser_node_create(parser, AST_METHOD_DECLARATION, parser->current.lexeme);
    }

    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    if (!is_constructor)
        parser_advance(parser);

    if (parser->current.type != TOKEN_NEWLINE) {
        parser_diagnostic(parser,
                "Parser error: expected a new line after method declaration.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type == TOKEN_RECEIVE) {
        parser_advance(parser);

        for (;;) {
            ASTNode *parameter;

            if (parser->current.type != TOKEN_IDENTIFIER &&
                parser->current.type != TOKEN_A) {
                parser_diagnostic(parser,
                        "Parser error: expected parameter name after 'receive'.\n");
                parser->failed = 1;
                ast_free(node);
                return NULL;
            }

            parameter = parser_node_create(parser, AST_IDENTIFIER, parser->current.lexeme);
            if (parameter == NULL) {
                parser->failed = 1;
                ast_free(node);
                return NULL;
            }

            if (node->left == NULL)
                node->left = parameter;
            else
                parameter_tail->next = parameter;
            parameter_tail = parameter;

            parser_advance(parser);
            if (parser->current.type != TOKEN_COMMA)
                break;
            parser_advance(parser);
        }

        if (parser->current.type != TOKEN_NEWLINE) {
            parser_diagnostic(parser,
                    "Parser error: expected a new line after method parameters.\n");
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }
        parser_advance(parser);
    }

    node->right = parser_block(parser, TOKEN_END, TOKEN_EOF);
    if (parser->failed || parser->current.type != TOKEN_END) {
        if (!parser->failed)
            parser_diagnostic(parser, "Parser error: expected 'end' for method.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }

    parser_advance(parser);
    return node;
}

static ASTNode *parser_create_statement(Parser *parser)
{
    parser_advance(parser);

    if (parser->current.type != TOKEN_A) {
        parser_diagnostic(parser, "Parser error: expected 'a' or 'an' after 'create'.\n");
        parser->failed = 1;
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type == TOKEN_FUNCTION)
        return parser_function_declaration(parser);
    if (parser->current.type == TOKEN_CLASS)
        return parser_class_declaration(parser);
    if (parser->current.type == TOKEN_OBJECT)
        return parser_object_creation(parser);

    parser_diagnostic(parser,
            "Parser error: expected 'function', 'class', or 'object' after 'create'.\n");
    parser->failed = 1;
    return NULL;
}

static ASTNode *parser_method_call(Parser *parser)
{
    ASTNode *node = parser_node_create(parser, AST_METHOD_CALL, NULL);
    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    parser_advance(parser);
    node->left = parser_or(parser);
    if (node->left == NULL) {
        ast_free(node);
        return NULL;
    }
    if (parser->current.type != TOKEN_TO) {
        parser_diagnostic(parser, "Parser error: expected 'to' before method name.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    parser_advance(parser);

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_diagnostic(parser, "Parser error: expected method name after 'to'.\n");
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    node->value = malloc(strlen(parser->current.lexeme) + 1);
    if (node->value == NULL) {
        parser->failed = 1;
        ast_free(node);
        return NULL;
    }
    strcpy(node->value, parser->current.lexeme);
    parser_advance(parser);

    if (parser->current.type == TOKEN_WITH) {
        ASTNode *tail = NULL;
        parser_advance(parser);

        for (;;) {
            ASTNode *argument = parser_or(parser);
            if (argument == NULL) {
                ast_free(node);
                return NULL;
            }
            if (node->right == NULL)
                node->right = argument;
            else
                tail->next = argument;
            tail = argument;
            if (parser->current.type != TOKEN_COMMA)
                break;
            parser_advance(parser);
        }
    }

    return node;
}


static char *parser_qualified_name(Parser *parser)
{
    char *name;
    size_t length;

    if (parser->current.type != TOKEN_IDENTIFIER) {
        parser_diagnostic(parser, "Parser error: expected a name.\n");
        parser->failed = 1;
        return NULL;
    }

    length = strlen(parser->current.lexeme);
    name = malloc(length + 1);

    if (name == NULL) {
        parser->failed = 1;
        return NULL;
    }

    memcpy(name, parser->current.lexeme, length + 1);
    parser_advance(parser);

    while (parser->current.type == TOKEN_DOT) {
        char *expanded;
        size_t segment_length;

        parser_advance(parser);

        if (parser->current.type != TOKEN_IDENTIFIER) {
            parser_diagnostic(parser, "Parser error: expected a name after '.'.\n");
            parser->failed = 1;
            free(name);
            return NULL;
        }

        segment_length = strlen(parser->current.lexeme);

        if (length > (size_t)-1 - segment_length - 2) {
            parser->failed = 1;
            free(name);
            return NULL;
        }

        expanded = realloc(name, length + segment_length + 2);

        if (expanded == NULL) {
            parser->failed = 1;
            free(name);
            return NULL;
        }

        name = expanded;
        name[length++] = '.';

        memcpy(name + length, parser->current.lexeme,
               segment_length + 1);

        length += segment_length;
        parser_advance(parser);
    }

    return name;
}

static ASTNode *parser_function_call(Parser *parser)
{
    ASTNode *node;
    ASTNode *argument_tail = NULL;
    char *name;

    parser_advance(parser); /* call */

    name = parser_qualified_name(parser);

    if (name == NULL)
        return NULL;

    node = parser_node_create(parser, AST_FUNCTION_CALL, name);
    free(name);

    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    if (parser->current.type == TOKEN_WITH) {
        parser_advance(parser);

        for (;;) {
            ASTNode *argument = parser_or(parser);

            if (argument == NULL) {
                ast_free(node);
                return NULL;
            }

            if (node->left == NULL)
                node->left = argument;
            else
                argument_tail->next = argument;

            argument_tail = argument;

            if (parser->current.type != TOKEN_COMMA)
                break;

            parser_advance(parser);
        }
    }

    return node;
}



static ASTNode *parser_import_statement(Parser *parser)
{
    ASTNode *node;
    ASTNode *tail = NULL;
    char *module_path;

    parser_advance(parser); /* from */
    module_path = parser_qualified_name(parser);

    if (module_path == NULL)
        return NULL;

    if (parser->current.type != TOKEN_IMPORT) {
        parser_diagnostic(parser, "Parser error: expected 'import' after module path.\n");
        parser->failed = 1;
        free(module_path);
        return NULL;
    }

    parser_advance(parser);

    node = parser_node_create(parser, AST_IMPORT, module_path);
    free(module_path);

    if (node == NULL) {
        parser->failed = 1;
        return NULL;
    }

    for (;;) {
        ASTNode *item;

        if (parser->current.type == TOKEN_STAR) {
            item = parser_node_create(parser, AST_IDENTIFIER, "*");
            parser_advance(parser);
        } else if (parser->current.type == TOKEN_IDENTIFIER) {
            item = parser_node_create(parser, AST_IDENTIFIER, parser->current.lexeme);
            parser_advance(parser);
        } else {
            parser_diagnostic(parser, "Parser error: expected imported name or '*'.\n");
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }

        if (item == NULL) {
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }

        if (parser->current.type == TOKEN_AS) {
            parser_advance(parser);

            if (parser->current.type != TOKEN_IDENTIFIER) {
                parser_diagnostic(parser, "Parser error: expected alias after 'as'.\n");
                parser->failed = 1;
                ast_free(item);
                ast_free(node);
                return NULL;
            }

            item->left = parser_node_create(parser, AST_IDENTIFIER,
                                    parser->current.lexeme);

            if (item->left == NULL) {
                parser->failed = 1;
                ast_free(item);
                ast_free(node);
                return NULL;
            }

            parser_advance(parser);
        }

        if (node->left == NULL)
            node->left = item;
        else
            tail->next = item;

        tail = item;

        if (parser->current.type != TOKEN_COMMA)
            break;

        parser_advance(parser);
    }

    return node;
}

static ASTNode *parser_export_statement(Parser *parser)
{
    ASTNode *declaration;
    ASTNode *node;

    parser_advance(parser); /* export */
    declaration = parser_statement(parser);

    if (declaration == NULL)
        return NULL;

    if (declaration->type != AST_FUNCTION_DECLARATION &&
        declaration->type != AST_VARIABLE_DECLARATION &&
        declaration->type != AST_CLASS_DECLARATION) {
        parser_diagnostic(parser,
                "Parser error: export must precede a function, variable, or class declaration.\n");
        parser->failed = 1;
        ast_free(declaration);
        return NULL;
    }

    node = parser_node_create(parser, AST_EXPORT, NULL);

    if (node == NULL) {
        parser->failed = 1;
        ast_free(declaration);
        return NULL;
    }

    node->left = declaration;
    return node;
}

static ASTNode *parser_statement(Parser *parser)
{
    ASTNode *node;

    if (parser->current.type == TOKEN_FROM)
        return parser_import_statement(parser);

    if (parser->current.type == TOKEN_EXPORT)
        return parser_export_statement(parser);

    if (parser->current.type == TOKEN_IF)
        return parser_if_statement(parser);

    if (parser->current.type == TOKEN_REPEAT)
        return parser_repeat_statement(parser);

    if (parser->current.type == TOKEN_WHILE)
        return parser_while_statement(parser);

    if (parser->current.type == TOKEN_CREATE)
        return parser_create_statement(parser);

    if (parser->current.type == TOKEN_ACTION ||
        parser->current.type == TOKEN_CONSTRUCTOR)
        return parser_method_declaration(parser);

    if (parser->current.type == TOKEN_AT) {
        ASTNode *method;

        parser_advance(parser);
        if (parser->current.type != TOKEN_IDENTIFIER ||
            strcmp(parser->current.lexeme, "noself") != 0) {
            parser_diagnostic(parser, "Parser error: expected 'noself' after '@'.\n");
            parser->failed = 1;
            return NULL;
        }
        parser_advance(parser);

        if (parser->current.type != TOKEN_NEWLINE) {
            parser_diagnostic(parser, "Parser error: expected a new line after '@noself'.\n");
            parser->failed = 1;
            return NULL;
        }
        parser_advance(parser);

        if (parser->current.type != TOKEN_ACTION) {
            parser_diagnostic(parser, "Parser error: '@noself' must precede an action.\n");
            parser->failed = 1;
            return NULL;
        }

        method = parser_method_declaration(parser);
        if (method != NULL)
            method->flags |= AST_FLAG_NOSELF;
        return method;
    }

    if (parser->current.type == TOKEN_SET) {
        ASTNode *target;
        ASTNode *node;

        parser_advance(parser);
        target = parser_or(parser);

        if (target == NULL)
            return NULL;
        if (target->type != AST_MEMBER_ACCESS) {
            parser_diagnostic(parser,
                    "Parser error: 'set' requires an object member such as person.name.\n");
            parser->failed = 1;
            ast_free(target);
            return NULL;
        }
        if (parser->current.type != TOKEN_AS) {
            parser_diagnostic(parser, "Parser error: expected 'as' in member assignment.\n");
            parser->failed = 1;
            ast_free(target);
            return NULL;
        }
        parser_advance(parser);

        node = parser_node_create(parser, AST_MEMBER_ASSIGNMENT, NULL);
        if (node == NULL) {
            parser->failed = 1;
            ast_free(target);
            return NULL;
        }
        node->left = target;
        node->right = parser_or(parser);
        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }
        return node;
    }

    if (parser->current.type == TOKEN_TELL)
        return parser_method_call(parser);

    if (parser->current.type == TOKEN_CALL)
        return parser_function_call(parser);

    if (parser->current.type == TOKEN_BREAK) {
        node = parser_node_create(parser, AST_BREAK, NULL);

        if (node == NULL) {
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        return node;
    }

    if (parser->current.type == TOKEN_CONTINUE) {
        node = parser_node_create(parser, AST_CONTINUE, NULL);

        if (node == NULL) {
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);
        return node;
    }

    if (parser->current.type == TOKEN_RETURN) {
        ASTNode *tail = NULL;

        parser_advance(parser);
        node = parser_node_create(parser, AST_RETURN, NULL);

        if (node == NULL) {
            parser->failed = 1;
            return NULL;
        }

        /* Allow return without a value. */
        if (parser->current.type == TOKEN_NEWLINE ||
            parser->current.type == TOKEN_EOF ||
            parser->current.type == TOKEN_END ||
            parser->current.type == TOKEN_OTHERWISE) {
            return node;
        }

        for (;;) {
            ASTNode *expression = parser_or(parser);

            if (expression == NULL) {
                ast_free(node);
                return NULL;
            }

            if (node->left == NULL)
                node->left = expression;
            else
                tail->next = expression;

            tail = expression;

            if (parser->current.type != TOKEN_COMMA)
                break;

            parser_advance(parser);
        }

        return node;
    }

    if (parser->current.type == TOKEN_REMEMBER) {
        ASTNode *name_tail = NULL;

        parser_advance(parser);

        if (parser->failed ||
            parser->current.type != TOKEN_IDENTIFIER) {
            parser_diagnostic(parser, "Parser error: expected variable name.\n");
            parser->failed = 1;
            return NULL;
        }

        node = parser_node_create(parser, AST_VARIABLE_DECLARATION,
                          parser->current.lexeme);

        if (node == NULL) {
            parser->failed = 1;
            return NULL;
        }

        parser_advance(parser);

        while (parser->current.type == TOKEN_COMMA) {
            ASTNode *name;

            parser_advance(parser);

            if (parser->current.type != TOKEN_IDENTIFIER) {
                parser_diagnostic(parser,
                        "Parser error: expected variable name after ','.\n");
                parser->failed = 1;
                ast_free(node);
                return NULL;
            }

            name = parser_node_create(parser, AST_IDENTIFIER, parser->current.lexeme);

            if (name == NULL) {
                parser->failed = 1;
                ast_free(node);
                return NULL;
            }

            if (node->left == NULL)
                node->left = name;
            else
                name_tail->next = name;

            name_tail = name;
            parser_advance(parser);
        }

        if (parser->failed || parser->current.type != TOKEN_AS) {
            parser_diagnostic(parser, "Parser error: expected 'as'.\n");
            parser->failed = 1;
            ast_free(node);
            return NULL;
        }

        parser_advance(parser);
        node->right = parser_or(parser);

        if (node->right == NULL) {
            ast_free(node);
            return NULL;
        }

        return node;
    }

    if (parser->current.type == TOKEN_SHOW) {
        parser_advance(parser);
        node = parser_node_create(parser, AST_SHOW, NULL);

        if (node == NULL) {
            parser->failed = 1;
            return NULL;
        }

        node->left = parser_or(parser);

        if (node->left == NULL) {
            ast_free(node);
            return NULL;
        }

        return node;
    }

    parser_diagnostic(parser, "Parser error: unexpected token '%s'.\n",
            parser->current.lexeme != NULL
                ? parser->current.lexeme : "unknown");

    parser->failed = 1;
    return NULL;
}

void parser_init(Parser *parser, const char *source)
{
    lexer_init(&parser->lexer, source);
    parser->has_current = 0;
    parser->failed = 0;
    parser->parsing_repeat_count = 0;
    parser->source_name = NULL;
    parser_advance(parser);
}

void parser_set_source_name(Parser *parser, const char *source_name)
{
    parser->source_name = source_name;
}

ASTNode *parser_parse(Parser *parser)
{
    ASTNode *program = parser_block(parser, TOKEN_EOF, TOKEN_EOF);

    if (parser->failed) {
        ast_free(program);
        return NULL;
    }

    return program;
}

void parser_destroy(Parser *parser)
{
    if (parser->has_current) {
        token_free(&parser->current);
        parser->has_current = 0;
    }
}
