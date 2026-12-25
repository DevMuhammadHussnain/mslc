#include "interpreter.h"
#include "parser.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ML_MAX_LOOP_ITERATIONS 1000000.0

static void runtime_diagnostic(
    const Interpreter *interpreter,
    const ASTNode *node,
    const char *message
)
{
    if (message == NULL) return;

    fprintf(stderr, "error: %s\n", message);

    if (interpreter == NULL || node == NULL ||
        node->line == 0 || node->column == 0) {
        return;
    }

    const char *path = interpreter->source_path != NULL
        ? interpreter->source_path : "<source>";
    const char *source = NULL;
    char *owned_source = NULL;

    if (interpreter->current_module != NULL &&
        interpreter->current_module->source != NULL) {
        source = interpreter->current_module->source;
    } else if (path[0] != '<') {
        FILE *file = fopen(path, "rb");
        if (file != NULL) {
            if (fseek(file, 0, SEEK_END) == 0) {
                long size = ftell(file);
                if (size >= 0 && fseek(file, 0, SEEK_SET) == 0) {
                    owned_source = malloc((size_t)size + 1);
                    if (owned_source != NULL) {
                        size_t read_count = fread(
                            owned_source, 1, (size_t)size, file
                        );
                        owned_source[read_count] = '\0';
                        source = owned_source;
                    }
                }
            }
            fclose(file);
        }
    }

    if (source == NULL) {
        fprintf(stderr, "  --> %s:%zu:%zu\n",
                path, node->line, node->column);
        free(owned_source);
        return;
    }

    const char *line_start = source;
    size_t current_line = 1;

    while (current_line < node->line && *line_start != '\0') {
        if (*line_start == '\n')
            current_line++;
        line_start++;
    }

    if (current_line != node->line) {
        fprintf(stderr, "  --> %s:%zu:%zu\n",
                path, node->line, node->column);
        free(owned_source);
        return;
    }

    const char *line_end = strchr(line_start, '\n');
    if (line_end == NULL)
        line_end = line_start + strlen(line_start);

    size_t line_length = (size_t)(line_end - line_start);
    fprintf(stderr, "  --> %s:%zu:%zu\n", path,
            node->line, node->column);
    fprintf(stderr, "   |\n");
    fprintf(stderr, "%2zu | %.*s\n",
            node->line, (int)line_length, line_start);
    fprintf(stderr, "   | ");

    for (size_t i = 1; i < node->column; i++)
        fputc(' ', stderr);

    fputs("^\n", stderr);
    free(owned_source);
}

static Environment *current_environment(Interpreter *interpreter)
{
    if (interpreter->call_depth > 0) {
        return &interpreter->call_stack[
            interpreter->call_depth - 1
        ].environment;
    }

    if (interpreter->current_module != NULL) {
        return &interpreter->current_module->environment;
    }

    return &interpreter->environment;
}

static Module *current_module_scope(const Interpreter *interpreter)
{
    if (interpreter->call_depth > 0) {
        return interpreter->call_stack[
            interpreter->call_depth - 1
        ].module;
    }

    return interpreter->current_module;
}

static void value_array_destroy(Value *values, size_t count)
{
    if (values == NULL) return;

    for (size_t i = 0; i < count; i++)
        value_destroy(&values[i]);

    free(values);
}

static int evaluate_expression(
    Interpreter *interpreter,
    const ASTNode *node,
    Value *result
);

static int execute_block(
    Interpreter *interpreter,
    const ASTNode *program
);

static int invoke_function(
    Interpreter *interpreter,
    const ASTNode *call,
    Value *result,
    int require_return,
    Value **returned_values,
    size_t *returned_count,
    Object *receiver
);

static int invoke_method(
    Interpreter *interpreter,
    const ASTNode *method_call,
    int require_return,
    Value *result
);

static int ask_text_equals(const char *text, const char *expected)
{
    while (*text && *expected) {
        if (tolower((unsigned char)*text) !=
            tolower((unsigned char)*expected)) {
            return 0;
        }
        text++;
        expected++;
    }

    return *text == '\0' && *expected == '\0';
}

static int evaluate_expression(
    Interpreter *interpreter,
    const ASTNode *node,
    Value *result
);

static int ask_default_matches(const char *type, const Value *value)
{
    if (strcmp(type, "str") == 0 || strcmp(type, "string") == 0)
        return value->type == VALUE_STRING;

    if (strcmp(type, "char") == 0)
        return value->type == VALUE_STRING &&
               value->as.string != NULL &&
               strlen(value->as.string) == 1;

    if (strcmp(type, "long") == 0)
        return value->type == VALUE_NUMBER &&
               isfinite(value->as.number) &&
               floor(value->as.number) == value->as.number &&
               (long double)value->as.number >= (long double)LONG_MIN &&
               (long double)value->as.number <= (long double)LONG_MAX;

    if (strcmp(type, "int") == 0 || strcmp(type, "integer") == 0) {
        return value->type == VALUE_NUMBER &&
               isfinite(value->as.number) &&
               floor(value->as.number) == value->as.number &&
               value->as.number >= INT_MIN &&
               value->as.number <= INT_MAX;
    }

    if (strcmp(type, "float") == 0 || strcmp(type, "double") == 0)
        return value->type == VALUE_NUMBER;

    if (strcmp(type, "bool") == 0 || strcmp(type, "boolean") == 0)
        return value->type == VALUE_BOOLEAN;

    return 0;
}

static int evaluate_ask(
    Interpreter *interpreter,
    const ASTNode *node,
    Value *result
)
{
    char buffer[4096];
    const char *type = node->value;
    const char *prompt = node->left != NULL ? node->left->value : "";

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        fprintf(stderr, "Runtime error: input ended while reading '%s'.\n",
                type);
        return 0;
    }

    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
        buffer[--length] = '\0';
    else {
        int next = fgetc(stdin);
        if (next != EOF && next != '\n') {
            while (next != EOF && next != '\n')
                next = fgetc(stdin);

            fprintf(stderr, "Runtime error: input is too long.\n");
            return 0;
        }
    }

    if (length > 0 && buffer[length - 1] == '\r')
        buffer[--length] = '\0';

    char *start = buffer;
    while (isspace((unsigned char)*start))
        start++;

    char *end_input = start + strlen(start);
    while (end_input > start && isspace((unsigned char)end_input[-1]))
        *--end_input = '\0';

    if (*start == '\0') {
        if (node->right == NULL) {
            fprintf(stderr, "Runtime error: ask requires non-empty input.\n");
            return 0;
        }

        if (!evaluate_expression(interpreter, node->right, result))
            return 0;

        if (!ask_default_matches(type, result)) {
            fprintf(stderr,
                    "Runtime error: default value does not match ask type '%s'.\n",
                    type);
            value_destroy(result);
            return 0;
        }

        return 1;
    }

    if (strcmp(type, "str") == 0 || strcmp(type, "string") == 0) {
        if (!value_string(result, buffer)) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            return 0;
        }
        return 1;
    }

    if (strcmp(type, "char") == 0) {
        if (strlen(start) != 1) {
            fprintf(stderr, "Runtime error: ask expected exactly one character.\n");
            return 0;
        }
        if (!value_string(result, start)) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            return 0;
        }
        return 1;
    }

    if (strcmp(type, "long") == 0) {
        char *end = NULL;
        errno = 0;
        long number = strtol(start, &end, 10);
        if (errno == ERANGE || end == start || end == NULL || *end != '\0') {
            fprintf(stderr, "Runtime error: ask expected 'long' input.\n");
            return 0;
        }
        *result = value_number((double)number);
        return 1;
    }

    if (strcmp(type, "int") == 0 || strcmp(type, "integer") == 0) {
        char *end = NULL;
        errno = 0;
        long number = strtol(start, &end, 10);

        while (end != NULL && isspace((unsigned char)*end))
            end++;

        if (errno == ERANGE || end == start || end == NULL ||
            *end != '\0' || number < INT_MIN || number > INT_MAX) {
            fprintf(stderr, "Runtime error: ask expected '%s' input.\n", type);
            return 0;
        }

        *result = value_number((double)number);
        return 1;
    }

    if (strcmp(type, "float") == 0) {
        char *end = NULL;
        errno = 0;
        float number = strtof(start, &end);

        while (end != NULL && isspace((unsigned char)*end))
            end++;

        if (errno == ERANGE || end == start || end == NULL ||
            *end != '\0' || !isfinite(number)) {
            fprintf(stderr, "Runtime error: ask expected 'float' input.\n");
            return 0;
        }

        *result = value_number((double)number);
        return 1;
    }

    if (strcmp(type, "double") == 0) {
        char *end = NULL;
        errno = 0;
        double number = strtod(start, &end);

        while (end != NULL && isspace((unsigned char)*end))
            end++;

        if (errno == ERANGE || end == start || end == NULL ||
            *end != '\0' || !isfinite(number)) {
            fprintf(stderr, "Runtime error: ask expected 'double' input.\n");
            return 0;
        }

        *result = value_number(number);
        return 1;
    }

    if (strcmp(type, "bool") == 0 || strcmp(type, "boolean") == 0) {
        if (ask_text_equals(start, "true") || strcmp(start, "1") == 0) {
            *result = value_boolean(1);
            return 1;
        }

        if (ask_text_equals(start, "false") || strcmp(start, "0") == 0) {
            *result = value_boolean(0);
            return 1;
        }

        fprintf(stderr, "Runtime error: ask expected 'bool' input.\n");
        return 0;
    }

    fprintf(stderr, "Runtime error: unsupported ask type '%s'.\n", type);
    return 0;
}

static int evaluate_expression(
    Interpreter *interpreter,
    const ASTNode *node,
    Value *result
)
{
    if (node == NULL) return 0;

    switch (node->type) {
        case AST_ASK:
            return evaluate_ask(interpreter, node, result);

        case AST_NUMBER: {
            char *end = NULL;
            errno = 0;

            double number = strtod(node->value, &end);

            if (errno == ERANGE ||
                end == node->value ||
                *end != '\0' ||
                !isfinite(number)) {
                fprintf(stderr, "Runtime error: invalid number.\n");
                return 0;
            }

            *result = value_number(number);
            return 1;
        }

        case AST_STRING:
            if (!value_string(result, node->value)) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }
            return 1;

        case AST_BOOLEAN:
            if (strcmp(node->value, "true") == 0) {
                *result = value_boolean(1);
                return 1;
            }

            if (strcmp(node->value, "false") == 0) {
                *result = value_boolean(0);
                return 1;
            }

            fprintf(stderr, "Runtime error: invalid boolean.\n");
            return 0;

        case AST_IDENTIFIER:
            if (!environment_get(
                    current_environment(interpreter),
                    node->value,
                    result)) {
                char message[512];
                snprintf(message, sizeof(message),
                         "Unknown variable '%s'.", node->value);
                runtime_diagnostic(interpreter, node, message);
                return 0;
            }
            return 1;

        case AST_MEMBER_ACCESS: {
            Value receiver;

            if (!evaluate_expression(interpreter, node->left, &receiver))
                return 0;
            if (receiver.type != VALUE_OBJECT || receiver.as.object == NULL) {
                fprintf(stderr,
                        "Runtime error: member access requires an object.\n");
                value_destroy(&receiver);
                return 0;
            }

            int found = environment_get(
                &receiver.as.object->fields,
                node->value,
                result
            );
            value_destroy(&receiver);
            if (!found) {
                fprintf(stderr, "Runtime error: unknown object member '%s'.\n",
                        node->value);
            }
            return found;
        }

        case AST_FUNCTION_CALL:
            return invoke_function(
                interpreter, node, result, 1, NULL, NULL, NULL
            );

        case AST_METHOD_CALL:
            return invoke_method(interpreter, node, 1, result);

        case AST_BINARY: {
            Value left;
            Value right;

            /* Unary NOT: it only has a right child. */
            if (strcmp(node->value, "not") == 0) {
                if (!evaluate_expression(
                        interpreter, node->right, &right)) {
                    return 0;
                }

                if (right.type != VALUE_BOOLEAN) {
                    fprintf(stderr,
                            "Runtime error: 'not' requires a boolean.\n");
                    value_destroy(&right);
                    return 0;
                }

                *result = value_boolean(!right.as.boolean);
                value_destroy(&right);
                return 1;
            }

            /* Unary minus: negate a numeric value. */
            if (strcmp(node->value, "negate") == 0) {
                if (!evaluate_expression(
                        interpreter, node->right, &right)) {
                    return 0;
                }

                if (right.type != VALUE_NUMBER) {
                    fprintf(stderr,
                            "Runtime error: unary minus requires a number.\n");
                    value_destroy(&right);
                    return 0;
                }

                *result = value_number(-right.as.number);
                value_destroy(&right);
                return 1;
            }

            if (!evaluate_expression(
                    interpreter, node->left, &left)) {
                return 0;
            }

            /* Logical AND and OR use short-circuit evaluation. */
            if (strcmp(node->value, "and") == 0 ||
                strcmp(node->value, "or") == 0) {

                if (left.type != VALUE_BOOLEAN) {
                    fprintf(stderr,
                            "Runtime error: logical operators require booleans.\n");
                    value_destroy(&left);
                    return 0;
                }

                int is_and = strcmp(node->value, "and") == 0;

                if (is_and && !left.as.boolean) {
                    *result = value_boolean(0);
                    value_destroy(&left);
                    return 1;
                }

                if (!is_and && left.as.boolean) {
                    *result = value_boolean(1);
                    value_destroy(&left);
                    return 1;
                }

                value_destroy(&left);

                if (!evaluate_expression(
                        interpreter, node->right, &right)) {
                    return 0;
                }

                if (right.type != VALUE_BOOLEAN) {
                    fprintf(stderr,
                            "Runtime error: logical operators require booleans.\n");
                    value_destroy(&right);
                    return 0;
                }

                *result = value_boolean(right.as.boolean);
                value_destroy(&right);
                return 1;
            }

            if (!evaluate_expression(
                    interpreter, node->right, &right)) {
                value_destroy(&left);
                return 0;
            }

            if ((strcmp(node->value, "+") == 0 ||
                 strcmp(node->value, "plus") == 0) &&
                left.type == VALUE_STRING &&
                right.type == VALUE_STRING) {
                size_t left_length = strlen(left.as.string);
                size_t right_length = strlen(right.as.string);
                char *joined = malloc(left_length + right_length + 1);

                if (joined == NULL) {
                    value_destroy(&left);
                    value_destroy(&right);
                    return 0;
                }

                memcpy(joined, left.as.string, left_length);
                memcpy(joined + left_length, right.as.string,
                       right_length + 1);

                value_destroy(&left);
                value_destroy(&right);
                if (!value_string(result, joined)) {
                    free(joined);
                    return 0;
                }
                free(joined);
                return 1;
            }

            if (left.type != VALUE_NUMBER ||
                right.type != VALUE_NUMBER) {
                fprintf(stderr,
                        "Runtime error: this operator requires numbers.\n");
                value_destroy(&left);
                value_destroy(&right);
                return 0;
            }

            double a = left.as.number;
            double b = right.as.number;
            double answer = 0;
            int comparison_result = 0;
            int is_comparison = 1;

            if (strcmp(node->value, "==") == 0) {
                comparison_result = (a == b);
            } else if (strcmp(node->value, "!=") == 0) {
                comparison_result = (a != b);
            } else if (strcmp(node->value, ">") == 0) {
                comparison_result = (a > b);
            } else if (strcmp(node->value, "<") == 0) {
                comparison_result = (a < b);
            } else if (strcmp(node->value, ">=") == 0) {
                comparison_result = (a >= b);
            } else if (strcmp(node->value, "<=") == 0) {
                comparison_result = (a <= b);
            } else {
                is_comparison = 0;
            }

            if (is_comparison) {
                value_destroy(&left);
                value_destroy(&right);
                *result = value_boolean(comparison_result);
                return 1;
            }

            if (strcmp(node->value, "+") == 0 ||
                strcmp(node->value, "plus") == 0) {
                answer = a + b;
            } else if (strcmp(node->value, "-") == 0 ||
                       strcmp(node->value, "minus") == 0) {
                answer = a - b;
            } else if (strcmp(node->value, "^") == 0) {
                answer = pow(a, b);
            } else if (strcmp(node->value, "*") == 0 ||
                       strcmp(node->value, "multiply") == 0) {
                answer = a * b;
            } else if (strcmp(node->value, "/") == 0 ||
                       strcmp(node->value, "divide") == 0) {
                if (b == 0) {
                    fprintf(stderr,
                            "Runtime error: division by zero.\n");
                    value_destroy(&left);
                    value_destroy(&right);
                    return 0;
                }
                answer = a / b;
            } else if (strcmp(node->value, "%") == 0 ||
                       strcmp(node->value, "modulo") == 0) {
                if (b == 0) {
                    fprintf(stderr,
                            "Runtime error: modulo by zero.\n");
                    value_destroy(&left);
                    value_destroy(&right);
                    return 0;
                }
                answer = fmod(a, b);
            } else {
                fprintf(stderr,
                        "Runtime error: unknown operator '%s'.\n",
                        node->value);
                value_destroy(&left);
                value_destroy(&right);
                return 0;
            }

            value_destroy(&left);
            value_destroy(&right);

            if (!isfinite(answer)) {
                fprintf(stderr,
                        "Runtime error: arithmetic result is not finite.\n");
                return 0;
            }

            *result = value_number(answer);
            return 1;
        }

        default:
            fprintf(stderr, "Runtime error: invalid expression.\n");
            return 0;
    }
}


static int register_function(
    Interpreter *interpreter,
    const char *name,
    const ASTNode *parameters,
    const ASTNode *body
)
{
    size_t parameter_count = 0;

    for (const ASTNode *parameter = parameters;
         parameter != NULL;
         parameter = parameter->next) {
        parameter_count++;
    }

    char **copied_parameters = NULL;

    if (parameter_count > 0) {
        copied_parameters = calloc(parameter_count, sizeof(char *));

        if (copied_parameters == NULL)
            return 0;

        size_t index = 0;

        for (const ASTNode *parameter = parameters;
             parameter != NULL;
             parameter = parameter->next) {
            size_t length = strlen(parameter->value);

            copied_parameters[index] = malloc(length + 1);

            if (copied_parameters[index] == NULL) {
                for (size_t i = 0; i < index; i++)
                    free(copied_parameters[i]);

                free(copied_parameters);
                return 0;
            }

            memcpy(copied_parameters[index],
                   parameter->value,
                   length + 1);
            index++;
        }
    }

    for (size_t i = 0; i < interpreter->function_count; i++) {
        if (strcmp(interpreter->functions[i].name, name) == 0 &&
            interpreter->functions[i].scope == interpreter->current_module) {
            Function *function = &interpreter->functions[i];

            for (size_t j = 0; j < function->parameter_count; j++)
                free(function->parameter_names[j]);

            free(function->parameter_names);

            function->parameter_names = copied_parameters;
            function->parameter_count = parameter_count;
            function->body = body;
            function->module = interpreter->current_module;
            function->scope = interpreter->current_module;
            return 1;
        }
    }

    if (interpreter->function_count == interpreter->function_capacity) {
        size_t new_capacity =
            interpreter->function_capacity == 0
                ? 8
                : interpreter->function_capacity * 2;

        if (new_capacity < interpreter->function_capacity ||
            new_capacity > (size_t)-1 / sizeof(Function)) {
            for (size_t i = 0; i < parameter_count; i++)
                free(copied_parameters[i]);

            free(copied_parameters);
            return 0;
        }

        Function *new_functions = realloc(
            interpreter->functions,
            new_capacity * sizeof(Function)
        );

        if (new_functions == NULL) {
            for (size_t i = 0; i < parameter_count; i++)
                free(copied_parameters[i]);

            free(copied_parameters);
            return 0;
        }

        interpreter->functions = new_functions;
        interpreter->function_capacity = new_capacity;
    }

    size_t name_length = strlen(name);
    char *copied_name = malloc(name_length + 1);

    if (copied_name == NULL) {
        for (size_t i = 0; i < parameter_count; i++)
            free(copied_parameters[i]);

        free(copied_parameters);
        return 0;
    }

    memcpy(copied_name, name, name_length + 1);

    Function *function =
        &interpreter->functions[interpreter->function_count];

    function->name = copied_name;
    function->parameter_names = copied_parameters;
    function->parameter_count = parameter_count;
    function->body = body;
    function->module = interpreter->current_module;
    function->scope = interpreter->current_module;

    interpreter->function_count++;
    return 1;
}

static const Function *find_function(
    const Interpreter *interpreter,
    const char *name
)
{
    Module *scope = current_module_scope(interpreter);

    for (size_t i = 0; i < interpreter->function_count; i++) {
        if (strcmp(interpreter->functions[i].name, name) == 0 &&
            interpreter->functions[i].scope == scope) {
            return &interpreter->functions[i];
        }
    }

    return NULL;
}

static const MLClass *find_class(
    const Interpreter *interpreter,
    const char *name
)
{
    Module *scope = current_module_scope(interpreter);

    for (size_t i = 0; i < interpreter->class_count; i++) {
        if (strcmp(interpreter->classes[i].name, name) == 0 &&
            interpreter->classes[i].scope == scope)
            return &interpreter->classes[i];
    }

    return NULL;
}

static void discard_functions_from(
    Interpreter *interpreter,
    size_t first
)
{
    while (interpreter->function_count > first) {
        Function *function =
            &interpreter->functions[interpreter->function_count - 1];

        free(function->name);

        for (size_t i = 0; i < function->parameter_count; i++)
            free(function->parameter_names[i]);

        free(function->parameter_names);
        interpreter->function_count--;
    }
}

static int register_class(
    Interpreter *interpreter,
    const ASTNode *declaration
)
{
    if (find_class(interpreter, declaration->value) != NULL) {
        fprintf(stderr, "Runtime error: class '%s' is already declared.\n",
                declaration->value);
        return 0;
    }

    /* Validate all members before changing the function table. */
    for (const ASTNode *member = declaration->right;
         member != NULL;
         member = member->next) {

        if (member->type == AST_VARIABLE_DECLARATION) {
            if (member->left != NULL) {
                fprintf(stderr,
                        "Runtime error: class fields must be declared one at a time.\n");
                return 0;
            }
            continue;
        }

        if (member->type != AST_METHOD_DECLARATION) {
            fprintf(stderr,
                    "Runtime error: classes may contain only fields and actions.\n");
            return 0;
        }

        for (const ASTNode *other = declaration->right;
             other != member;
             other = other->next) {
            if (other->type == AST_METHOD_DECLARATION &&
                strcmp(other->value, member->value) == 0) {
                fprintf(stderr,
                        "Runtime error: method '%s' is declared more than once.\n",
                        member->value);
                return 0;
            }
        }

        size_t class_length = strlen(declaration->value);
        size_t method_length = strlen(member->value);

        if (class_length > (size_t)-1 - method_length - 2) {
            fprintf(stderr, "Runtime error: method name is too long.\n");
            return 0;
        }

        size_t name_length = class_length + method_length + 2;
        char *qualified_name = malloc(name_length);

        if (qualified_name == NULL) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            return 0;
        }

        snprintf(qualified_name, name_length, "%s.%s",
                 declaration->value, member->value);

        int collision = find_function(interpreter, qualified_name) != NULL;
        free(qualified_name);

        if (collision) {
            fprintf(stderr,
                    "Runtime error: method '%s.%s' conflicts with an existing function.\n",
                    declaration->value, member->value);
            return 0;
        }
    }

    /* Reserve class storage before registering any methods. */
    if (interpreter->class_count == interpreter->class_capacity) {
        size_t new_capacity = interpreter->class_capacity == 0
            ? 4 : interpreter->class_capacity * 2;

        if (new_capacity < interpreter->class_capacity ||
            new_capacity > (size_t)-1 / sizeof(MLClass)) {
            fprintf(stderr, "Runtime error: too many classes.\n");
            return 0;
        }

        MLClass *classes = realloc(
            interpreter->classes,
            new_capacity * sizeof(MLClass)
        );

        if (classes == NULL) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            return 0;
        }

        interpreter->classes = classes;
        interpreter->class_capacity = new_capacity;
    }

    size_t length = strlen(declaration->value);
    char *name = malloc(length + 1);

    if (name == NULL) {
        fprintf(stderr, "Runtime error: out of memory.\n");
        return 0;
    }

    memcpy(name, declaration->value, length + 1);

    /* Register methods. Roll back all additions if any registration fails. */
    size_t original_function_count = interpreter->function_count;

    for (const ASTNode *member = declaration->right;
         member != NULL;
         member = member->next) {
        if (member->type != AST_METHOD_DECLARATION)
            continue;

        size_t name_length =
            strlen(declaration->value) + strlen(member->value) + 2;

        char *qualified_name = malloc(name_length);

        if (qualified_name == NULL) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            discard_functions_from(interpreter, original_function_count);
            free(name);
            return 0;
        }

        snprintf(qualified_name, name_length, "%s.%s",
                 declaration->value, member->value);

        int registered = register_function(
            interpreter,
            qualified_name,
            member->left,
            member->right
        );

        free(qualified_name);

        if (!registered) {
            fprintf(stderr,
                    "Runtime error: could not register method '%s.%s'.\n",
                    declaration->value, member->value);
            discard_functions_from(interpreter, original_function_count);
            free(name);
            return 0;
        }
    }

    interpreter->classes[interpreter->class_count].name = name;
    interpreter->classes[interpreter->class_count].declaration = declaration;
    interpreter->classes[interpreter->class_count].module =
        interpreter->current_module;
    interpreter->classes[interpreter->class_count].scope =
        interpreter->current_module;
    interpreter->class_count++;

    return 1;
}

static int invoke_function(
    Interpreter *interpreter,
    const ASTNode *call,
    Value *result,
    int require_return,
    Value **returned_values,
    size_t *returned_count,
    Object *receiver
)
{
    const Function *function = find_function(interpreter, call->value);

    if (returned_values != NULL)
        *returned_values = NULL;

    if (returned_count != NULL)
        *returned_count = 0;

    /* Built-in square root function. */
    if (strcmp(call->value, "sqrt") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr,
                    "Runtime error: function 'sqrt' expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr,
                    "Runtime error: sqrt requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        if (input.as.number < 0) {
            fprintf(stderr,
                    "Runtime error: sqrt cannot accept a negative number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = sqrt(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in power function. */
    if (strcmp(call->value, "pow") == 0) {
        const ASTNode *first = call->left;
        const ASTNode *second = first ? first->next : NULL;

        if (first == NULL || second == NULL || second->next != NULL) {
            fprintf(stderr, "Runtime error: pow expects exactly 2 arguments.\n");
            return 0;
        }

        Value base;
        Value exponent;

        if (!evaluate_expression(interpreter, first, &base))
            return 0;

        if (!evaluate_expression(interpreter, second, &exponent)) {
            value_destroy(&base);
            return 0;
        }

        if (base.type != VALUE_NUMBER ||
            exponent.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: pow requires two numbers.\n");
            value_destroy(&base);
            value_destroy(&exponent);
            return 0;
        }

        double answer = pow(base.as.number, exponent.as.number);

        value_destroy(&base);
        value_destroy(&exponent);

        if (!isfinite(answer)) {
            fprintf(stderr, "Runtime error: pow produced an invalid result.\n");
            return 0;
        }

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in absolute value function. */
    if (strcmp(call->value, "abs") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: abs expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: abs requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = fabs(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in rounding function. */
    if (strcmp(call->value, "round") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: round expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: round requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = round(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in floor function. */
    if (strcmp(call->value, "floor") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: floor expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: floor requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = floor(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in ceiling function. */
    if (strcmp(call->value, "ceil") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: ceil expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: ceil requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = ceil(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in minimum function. */
    if (strcmp(call->value, "min") == 0) {
        const ASTNode *first = call->left;
        const ASTNode *second = first ? first->next : NULL;

        if (first == NULL || second == NULL || second->next != NULL) {
            fprintf(stderr, "Runtime error: min expects exactly 2 arguments.\n");
            return 0;
        }

        Value a;
        Value b;

        if (!evaluate_expression(interpreter, first, &a))
            return 0;

        if (!evaluate_expression(interpreter, second, &b)) {
            value_destroy(&a);
            return 0;
        }

        if (a.type != VALUE_NUMBER || b.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: min requires two numbers.\n");
            value_destroy(&a);
            value_destroy(&b);
            return 0;
        }

        double answer = a.as.number < b.as.number
            ? a.as.number : b.as.number;

        value_destroy(&a);
        value_destroy(&b);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in maximum function. */
    if (strcmp(call->value, "max") == 0) {
        const ASTNode *first = call->left;
        const ASTNode *second = first ? first->next : NULL;

        if (first == NULL || second == NULL || second->next != NULL) {
            fprintf(stderr, "Runtime error: max expects exactly 2 arguments.\n");
            return 0;
        }

        Value a;
        Value b;

        if (!evaluate_expression(interpreter, first, &a))
            return 0;

        if (!evaluate_expression(interpreter, second, &b)) {
            value_destroy(&a);
            return 0;
        }

        if (a.type != VALUE_NUMBER || b.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: max requires two numbers.\n");
            value_destroy(&a);
            value_destroy(&b);
            return 0;
        }

        double answer = a.as.number > b.as.number
            ? a.as.number : b.as.number;

        value_destroy(&a);
        value_destroy(&b);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in base-10 logarithm function. */
    if (strcmp(call->value, "log10") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: log10 expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: log10 requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        if (input.as.number <= 0) {
            fprintf(stderr, "Runtime error: log10 requires a positive number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = log10(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in natural logarithm function. */
    if (strcmp(call->value, "ln") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: ln expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: ln requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        if (input.as.number <= 0) {
            fprintf(stderr, "Runtime error: ln requires a positive number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = log(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in exponential function. */
    if (strcmp(call->value, "exp") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: exp expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: exp requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = exp(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in sine function (input in radians). */
    if (strcmp(call->value, "sin") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: sin expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: sin requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = sin(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in cosine function (input in radians). */
    if (strcmp(call->value, "cos") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: cos expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: cos requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = cos(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in tangent function (input in radians). */
    if (strcmp(call->value, "tan") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: tan expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: tan requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = tan(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in inverse sine function (result in radians). */
    if (strcmp(call->value, "asin") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: asin expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: asin requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        if (input.as.number < -1.0 || input.as.number > 1.0) {
            fprintf(stderr, "Runtime error: asin input must be between -1 and 1.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = asin(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }

    /* Built-in inverse cosine function (result in radians). */
    if (strcmp(call->value, "acos") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: acos expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: acos requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        if (input.as.number < -1.0 || input.as.number > 1.0) {
            fprintf(stderr, "Runtime error: acos input must be between -1 and 1.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = acos(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in inverse tangent function (result in radians). */
    if (strcmp(call->value, "atan") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: atan expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: atan requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = atan(input.as.number);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in radians-to-degrees conversion. */
    if (strcmp(call->value, "degrees") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: degrees expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: degrees requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = input.as.number * (180.0 / 3.14159265358979323846);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in degrees-to-radians conversion. */
    if (strcmp(call->value, "radians") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: radians expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: radians requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = input.as.number * (3.14159265358979323846 / 180.0);
        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in sign function. */
    if (strcmp(call->value, "sign") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: sign expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: sign requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double answer = 0.0;

        if (input.as.number > 0.0)
            answer = 1.0;
        else if (input.as.number < 0.0)
            answer = -1.0;

        value_destroy(&input);

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in even-number checker. */
    if (strcmp(call->value, "is_even") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_even expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_even requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        int answer = (fmod(input.as.number, 2.0) == 0.0);
        value_destroy(&input);

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in odd-number checker. */
    if (strcmp(call->value, "is_odd") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_odd expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_odd requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        int answer = (fmod(input.as.number, 2.0) != 0.0);
        value_destroy(&input);

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in greatest common divisor using the Euclidean algorithm. */
    if (strcmp(call->value, "gcd") == 0) {
        const ASTNode *first_argument = call->left;
        const ASTNode *second_argument =
            first_argument != NULL ? first_argument->next : NULL;

        if (first_argument == NULL ||
            second_argument == NULL ||
            second_argument->next != NULL) {
            fprintf(stderr, "Runtime error: gcd expects exactly 2 arguments.\n");
            return 0;
        }

        Value first;
        Value second;

        if (!evaluate_expression(interpreter, first_argument, &first))
            return 0;

        if (!evaluate_expression(interpreter, second_argument, &second)) {
            value_destroy(&first);
            return 0;
        }

        if (first.type != VALUE_NUMBER || second.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: gcd requires numeric arguments.\n");
            value_destroy(&first);
            value_destroy(&second);
            return 0;
        }

        double a = first.as.number;
        double b = second.as.number;

        value_destroy(&first);
        value_destroy(&second);

        if (!isfinite(a) || !isfinite(b) ||
            trunc(a) != a || trunc(b) != b) {
            fprintf(stderr, "Runtime error: gcd requires finite integers.\n");
            return 0;
        }

        if (fabs(a) > 9007199254740991.0 ||
            fabs(b) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: gcd arguments are too large.\n");
            return 0;
        }

        a = fabs(a);
        b = fabs(b);

        while (b != 0.0) {
            double remainder = fmod(a, b);
            a = b;
            b = remainder;
        }

        double answer = a;

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in least common multiple using the Euclidean algorithm. */
    if (strcmp(call->value, "lcm") == 0) {
        const ASTNode *first_argument = call->left;
        const ASTNode *second_argument =
            first_argument != NULL ? first_argument->next : NULL;

        if (first_argument == NULL ||
            second_argument == NULL ||
            second_argument->next != NULL) {
            fprintf(stderr, "Runtime error: lcm expects exactly 2 arguments.\n");
            return 0;
        }

        Value first;
        Value second;

        if (!evaluate_expression(interpreter, first_argument, &first))
            return 0;

        if (!evaluate_expression(interpreter, second_argument, &second)) {
            value_destroy(&first);
            return 0;
        }

        if (first.type != VALUE_NUMBER || second.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: lcm requires numeric arguments.\n");
            value_destroy(&first);
            value_destroy(&second);
            return 0;
        }

        double a = first.as.number;
        double b = second.as.number;

        value_destroy(&first);
        value_destroy(&second);

        if (!isfinite(a) || !isfinite(b) ||
            trunc(a) != a || trunc(b) != b) {
            fprintf(stderr, "Runtime error: lcm requires finite integers.\n");
            return 0;
        }

        if (fabs(a) > 9007199254740991.0 ||
            fabs(b) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: lcm arguments are too large.\n");
            return 0;
        }

        a = fabs(a);
        b = fabs(b);

        double x = a;
        double y = b;

        while (y != 0.0) {
            double remainder = fmod(x, y);
            x = y;
            y = remainder;
        }

        double answer = 0.0;

        if (x != 0.0) {
            double reduced = a / x;

            if (reduced > 0.0 && b > 9007199254740991.0 / reduced) {
                fprintf(stderr, "Runtime error: lcm result is too large.\n");
                return 0;
            }

            answer = reduced * b;
        }

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in prime number checker. */
    if (strcmp(call->value, "is_prime") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_prime expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_prime requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_prime requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_prime argument is too large.\n");
            return 0;
        }

        int answer = 1;

        if (number < 2.0) {
            answer = 0;
        } else if (number > 2.0 && fmod(number, 2.0) == 0.0) {
            answer = 0;
        } else {
            for (double divisor = 3.0;
                 divisor <= number / divisor;
                 divisor += 2.0) {
                if (fmod(number, divisor) == 0.0) {
                    answer = 0;
                    break;
                }
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in factorial function. */
    if (strcmp(call->value, "factorial") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: factorial expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: factorial requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: factorial requires a finite integer.\n");
            return 0;
        }

        if (number < 0.0) {
            fprintf(stderr, "Runtime error: factorial does not accept negative numbers.\n");
            return 0;
        }

        if (number > 18.0) {
            fprintf(stderr, "Runtime error: factorial result is too large.\n");
            return 0;
        }

        double answer = 1.0;

        for (double i = 2.0; i <= number; i += 1.0) {
            answer *= i;
        }

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in perfect number checker. */
    if (strcmp(call->value, "is_perfect") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_perfect expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_perfect requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_perfect requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_perfect argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number > 1.0) {
            double sum = 1.0;

            for (double divisor = 2.0;
                 divisor <= number / divisor;
                 divisor += 1.0) {

                if (fmod(number, divisor) == 0.0) {
                    sum += divisor;

                    double paired = number / divisor;

                    if (paired != divisor)
                        sum += paired;

                    if (sum > number)
                        break;
                }
            }

            answer = (sum == number);
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in sum of digits function. */
    if (strcmp(call->value, "sum_of_digits") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: sum_of_digits expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: sum_of_digits requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: sum_of_digits requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: sum_of_digits argument is too large.\n");
            return 0;
        }

        number = fabs(number);

        double answer = 0.0;

        while (number >= 1.0) {
            double digit = fmod(number, 10.0);
            answer += digit;
            number = floor(number / 10.0);
        }

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in reverse number function. */
    if (strcmp(call->value, "reverse_number") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: reverse_number expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: reverse_number requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: reverse_number requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: reverse_number argument is too large.\n");
            return 0;
        }

        double sign = number < 0.0 ? -1.0 : 1.0;
        number = fabs(number);

        double answer = 0.0;

        while (number >= 1.0) {
            double digit = fmod(number, 10.0);

            if (answer > (9007199254740991.0 - digit) / 10.0) {
                fprintf(stderr, "Runtime error: reverse_number result is too large.\n");
                return 0;
            }

            answer = answer * 10.0 + digit;
            number = floor(number / 10.0);
        }

        answer *= sign;

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in number palindrome checker. */
    if (strcmp(call->value, "is_palindrome") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_palindrome expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_palindrome requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_palindrome requires a finite integer.\n");
            return 0;
        }

        if (number < 0.0) {
            fprintf(stderr, "Runtime error: is_palindrome does not accept negative numbers.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_palindrome argument is too large.\n");
            return 0;
        }

        double original = number;
        double reversed = 0.0;

        while (number >= 1.0) {
            double digit = fmod(number, 10.0);
            reversed = reversed * 10.0 + digit;
            number = floor(number / 10.0);
        }

        int answer = (original == reversed);

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in count digits function. */
    if (strcmp(call->value, "count_digits") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: count_digits expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: count_digits requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: count_digits requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: count_digits argument is too large.\n");
            return 0;
        }

        number = fabs(number);

        double answer = 1.0;

        while (number >= 10.0) {
            number = floor(number / 10.0);
            answer += 1.0;
        }

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in Armstrong number checker. */
    if (strcmp(call->value, "is_armstrong") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_armstrong expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_armstrong requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_armstrong requires a finite integer.\n");
            return 0;
        }

        if (number < 0.0) {
            fprintf(stderr, "Runtime error: is_armstrong does not accept negative numbers.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_armstrong argument is too large.\n");
            return 0;
        }

        double original = number;
        double remaining = number;
        int digits = 1;

        while (remaining >= 10.0) {
            remaining = floor(remaining / 10.0);
            digits++;
        }

        remaining = original;
        double sum = 0.0;

        while (remaining >= 1.0) {
            double digit = fmod(remaining, 10.0);
            sum += pow(digit, (double)digits);
            remaining = floor(remaining / 10.0);
        }

        int answer = (sum == original);

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in Fibonacci number function. */
    if (strcmp(call->value, "fibonacci") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: fibonacci expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: fibonacci requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: fibonacci requires a finite integer.\n");
            return 0;
        }

        if (number < 0.0) {
            fprintf(stderr, "Runtime error: fibonacci does not accept negative numbers.\n");
            return 0;
        }

        if (number > 78.0) {
            fprintf(stderr, "Runtime error: fibonacci argument must not exceed 78.\n");
            return 0;
        }

        double previous = 0.0;
        double current = 1.0;

        for (int i = 0; i < (int)number; i++) {
            double next = previous + current;
            previous = current;
            current = next;
        }

        double answer = previous;

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in GCD for multiple integers. */
    if (strcmp(call->value, "gcd_list") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next == NULL) {
            fprintf(stderr, "Runtime error: gcd_list expects at least 2 arguments.\n");
            return 0;
        }

        double answer = 0.0;

        for (; argument != NULL; argument = argument->next) {
            Value input;

            if (!evaluate_expression(interpreter, argument, &input))
                return 0;

            if (input.type != VALUE_NUMBER) {
                fprintf(stderr, "Runtime error: gcd_list requires numeric arguments.\n");
                value_destroy(&input);
                return 0;
            }

            double number = input.as.number;
            value_destroy(&input);

            if (!isfinite(number) || trunc(number) != number) {
                fprintf(stderr, "Runtime error: gcd_list requires finite integers.\n");
                return 0;
            }

            if (fabs(number) > 9007199254740991.0) {
                fprintf(stderr, "Runtime error: gcd_list arguments are too large.\n");
                return 0;
            }

            number = fabs(number);

            double a = answer;
            double b = number;

            while (b != 0.0) {
                double remainder = fmod(a, b);
                a = b;
                b = remainder;
            }

            answer = a;
        }

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in LCM for multiple integers. */
    if (strcmp(call->value, "lcm_list") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next == NULL) {
            fprintf(stderr, "Runtime error: lcm_list expects at least 2 arguments.\n");
            return 0;
        }

        double answer = 1.0;

        for (; argument != NULL; argument = argument->next) {
            Value input;

            if (!evaluate_expression(interpreter, argument, &input))
                return 0;

            if (input.type != VALUE_NUMBER) {
                fprintf(stderr, "Runtime error: lcm_list requires numeric arguments.\n");
                value_destroy(&input);
                return 0;
            }

            double number = input.as.number;
            value_destroy(&input);

            if (!isfinite(number) || trunc(number) != number) {
                fprintf(stderr, "Runtime error: lcm_list requires finite integers.\n");
                return 0;
            }

            if (fabs(number) > 9007199254740991.0) {
                fprintf(stderr, "Runtime error: lcm_list arguments are too large.\n");
                return 0;
            }

            number = fabs(number);

            if (answer == 0.0 || number == 0.0) {
                answer = 0.0;
                continue;
            }

            double a = answer;
            double b = number;

            while (b != 0.0) {
                double remainder = fmod(a, b);
                a = b;
                b = remainder;
            }

            double reduced = answer / a;

            if (reduced > 9007199254740991.0 / number) {
                fprintf(stderr, "Runtime error: lcm_list result is too large.\n");
                return 0;
            }

            answer = reduced * number;
        }

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of two checker. */
    if (strcmp(call->value, "is_power_of_two") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_two expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_two requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_two requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_two argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 2.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 2.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of three checker. */
    if (strcmp(call->value, "is_power_of_three") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_three expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_three requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_three requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_three argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 3.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 3.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of five checker. */
    if (strcmp(call->value, "is_power_of_five") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_five expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_five requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_five requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_five argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 5.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 5.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in arbitrary integer power checker. */
    if (strcmp(call->value, "is_power_of") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next == NULL ||
            argument->next->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of expects exactly 2 arguments.\n");
            return 0;
        }

        Value number_value;
        Value base_value;

        if (!evaluate_expression(interpreter, argument, &number_value))
            return 0;

        if (!evaluate_expression(interpreter, argument->next, &base_value)) {
            value_destroy(&number_value);
            return 0;
        }

        if (number_value.type != VALUE_NUMBER ||
            base_value.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of requires numeric arguments.\n");
            value_destroy(&number_value);
            value_destroy(&base_value);
            return 0;
        }

        double number = number_value.as.number;
        double base = base_value.as.number;

        value_destroy(&number_value);
        value_destroy(&base_value);

        if (!isfinite(number) || !isfinite(base) ||
            trunc(number) != number || trunc(base) != base) {
            fprintf(stderr, "Runtime error: is_power_of requires finite integers.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0 ||
            fabs(base) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of arguments are too large.\n");
            return 0;
        }

        int answer = 0;

        if (base == 0.0) {
            answer = (number == 0.0);
        } else if (base == 1.0) {
            answer = (number == 1.0);
        } else if (base == -1.0) {
            answer = (number == 1.0 || number == -1.0);
        } else if (number == 1.0) {
            answer = 1;
        } else if (number != 0.0) {
            double current = number;
            answer = 1;

            while (current != 1.0) {
                if (fmod(current, base) != 0.0) {
                    answer = 0;
                    break;
                }

                current = current / base;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in perfect square checker. */
    if (strcmp(call->value, "is_perfect_square") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_perfect_square expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_perfect_square requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_perfect_square requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_perfect_square argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 0.0) {
            double root = floor(sqrt(number));
            answer = (root * root == number);
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in perfect cube checker. */
    if (strcmp(call->value, "is_perfect_cube") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_perfect_cube expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_perfect_cube requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_perfect_cube requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_perfect_cube argument is too large.\n");
            return 0;
        }

        double root = cbrt(number);
        double nearest = round(root);
        double cube = nearest * nearest * nearest;

        int answer = (cube == number);

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of ten checker. */
    if (strcmp(call->value, "is_power_of_ten") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_ten expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_ten requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_ten requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_ten argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 10.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 10.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of six checker. */
    if (strcmp(call->value, "is_power_of_six") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_six expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_six requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_six requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_six argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 6.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 6.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of seven checker. */
    if (strcmp(call->value, "is_power_of_seven") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_seven expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_seven requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_seven requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_seven argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 7.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 7.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of eight checker. */
    if (strcmp(call->value, "is_power_of_eight") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_eight expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_eight requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_eight requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_eight argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 8.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 8.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in power of nine checker. */
    if (strcmp(call->value, "is_power_of_nine") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_nine expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_nine requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_power_of_nine requires a finite integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_nine argument is too large.\n");
            return 0;
        }

        int answer = 0;

        if (number >= 1.0) {
            answer = 1;

            while (number > 1.0) {
                if (fmod(number, 9.0) != 0.0) {
                    answer = 0;
                    break;
                }

                number = number / 9.0;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in general power-of-base checker. */
    if (strcmp(call->value, "is_power_of_base") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next == NULL ||
            argument->next->next != NULL) {
            fprintf(stderr, "Runtime error: is_power_of_base expects exactly 2 arguments.\n");
            return 0;
        }

        Value number_value;
        Value base_value;

        if (!evaluate_expression(interpreter, argument, &number_value))
            return 0;

        if (!evaluate_expression(interpreter, argument->next, &base_value)) {
            value_destroy(&number_value);
            return 0;
        }

        if (number_value.type != VALUE_NUMBER ||
            base_value.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_power_of_base requires numeric arguments.\n");
            value_destroy(&number_value);
            value_destroy(&base_value);
            return 0;
        }

        double number = number_value.as.number;
        double base = base_value.as.number;

        value_destroy(&number_value);
        value_destroy(&base_value);

        if (!isfinite(number) || !isfinite(base) ||
            trunc(number) != number || trunc(base) != base) {
            fprintf(stderr, "Runtime error: is_power_of_base requires finite integers.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0 ||
            fabs(base) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_power_of_base arguments are too large.\n");
            return 0;
        }

        int answer = 0;

        if (base == 0.0) {
            answer = (number == 0.0);
        } else if (base == 1.0) {
            answer = (number == 1.0);
        } else if (base == -1.0) {
            answer = (number == 1.0 || number == -1.0);
        } else if (number == 1.0) {
            answer = 1;
        } else if (number != 0.0) {
            double current = number;
            answer = 1;

            while (current != 1.0) {
                if (fmod(current, base) != 0.0) {
                    answer = 0;
                    break;
                }

                current = current / base;
            }
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in integer square root function. */
    if (strcmp(call->value, "isqrt") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: isqrt expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: isqrt requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: isqrt requires a finite integer.\n");
            return 0;
        }

        if (number < 0.0) {
            fprintf(stderr, "Runtime error: isqrt requires a non-negative integer.\n");
            return 0;
        }

        if (number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: isqrt argument is too large.\n");
            return 0;
        }

        double answer = floor(sqrt(number));

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in integer cube root function. */
    if (strcmp(call->value, "icbrt") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: icbrt expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: icbrt requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: icbrt requires a finite integer.\n");
            return 0;
        }

        if (fabs(number) > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: icbrt argument is too large.\n");
            return 0;
        }

        double answer = trunc(cbrt(number));

        *result = value_number(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_number(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in triangular number checker. */
    if (strcmp(call->value, "is_triangular") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_triangular expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_triangular requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_triangular requires a finite integer.\n");
            return 0;
        }

        if (number < 0.0 ||
            number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_triangular requires a non-negative safe integer.\n");
            return 0;
        }

        double discriminant = 8.0 * number + 1.0;
        double root = floor(sqrt(discriminant));
        int answer = (root * root == discriminant);

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }


    /* Built-in Fibonacci number checker. */
    if (strcmp(call->value, "is_fibonacci") == 0) {
        const ASTNode *argument = call->left;

        if (argument == NULL || argument->next != NULL) {
            fprintf(stderr, "Runtime error: is_fibonacci expects exactly 1 argument.\n");
            return 0;
        }

        Value input;

        if (!evaluate_expression(interpreter, argument, &input))
            return 0;

        if (input.type != VALUE_NUMBER) {
            fprintf(stderr, "Runtime error: is_fibonacci requires a number.\n");
            value_destroy(&input);
            return 0;
        }

        double number = input.as.number;
        value_destroy(&input);

        if (!isfinite(number) || trunc(number) != number) {
            fprintf(stderr, "Runtime error: is_fibonacci requires a finite integer.\n");
            return 0;
        }

        if (number < 0.0 ||
            number > 9007199254740991.0) {
            fprintf(stderr, "Runtime error: is_fibonacci requires a non-negative safe integer.\n");
            return 0;
        }

        double previous = 0.0;
        double current = 1.0;
        int answer = 0;

        if (number == 0.0) {
            answer = 1;
        } else {
            while (current < number) {
                double next = previous + current;
                previous = current;
                current = next;
            }

            answer = (current == number);
        }

        *result = value_boolean(answer);

        if (returned_values != NULL && returned_count != NULL) {
            *returned_values = malloc(sizeof(Value));

            if (*returned_values == NULL) {
                fprintf(stderr, "Runtime error: out of memory.\n");
                return 0;
            }

            (*returned_values)[0] = value_boolean(answer);
            *returned_count = 1;
        }

        return 1;
    }

    if (function == NULL) {
        fprintf(stderr, "Runtime error: unknown function '%s'.\n", call->value);
        return 0;
    }

    if (interpreter->call_depth >= ML_MAX_CALL_DEPTH) {
        fprintf(stderr, "Runtime error: maximum function call depth exceeded.\n");
        return 0;
    }

    const size_t parameter_count = function->parameter_count;
    char **parameter_names = function->parameter_names;
    const ASTNode *body = function->body;

    size_t argument_count = 0;

    for (const ASTNode *argument = call->left;
         argument != NULL;
         argument = argument->next) {
        argument_count++;
    }

    if (argument_count != parameter_count) {
        fprintf(stderr,
                "Runtime error: function '%s' expects %zu argument(s), but received %zu.\n",
                call->value,
                parameter_count,
                argument_count);
        return 0;
    }

    Value *arguments = NULL;

    if (argument_count > 0) {
        arguments = calloc(argument_count, sizeof(Value));

        if (arguments == NULL) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            return 0;
        }
    }

    size_t index = 0;

    for (const ASTNode *argument = call->left;
         argument != NULL;
         argument = argument->next) {
        if (!evaluate_expression(interpreter, argument, &arguments[index])) {
            value_array_destroy(arguments, index);
            return 0;
        }

        index++;
    }

    CallFrame *frame = &interpreter->call_stack[interpreter->call_depth];

    environment_init(&frame->environment);
    if (function->module != NULL) {
        frame->environment.parent = &function->module->environment;
    } else {
        frame->environment.parent = interpreter->call_depth == 0
            ? &interpreter->environment
            : &interpreter->call_stack[
                interpreter->call_depth - 1
            ].environment;
    }

    frame->module = function->module;
    frame->has_return = 0;
    frame->return_values = NULL;
    frame->return_count = 0;

    interpreter->call_depth++;

    if (receiver != NULL) {
        Value self = value_object(receiver);

        if (!environment_set(&frame->environment, "self", &self) ||
            !environment_set(&frame->environment, "this", &self)) {
            fprintf(stderr, "Runtime error: could not bind method receiver.\n");
            value_array_destroy(arguments, argument_count);
            environment_destroy(&frame->environment);
            interpreter->call_depth--;
            return 0;
        }
    }

    for (size_t i = 0; i < parameter_count; i++) {
        int stored = environment_set(
            &frame->environment,
            parameter_names[i],
            &arguments[i]
        );

        value_destroy(&arguments[i]);

        if (!stored) {
            fprintf(stderr,
                    "Runtime error: could not store function argument.\n");

            for (size_t j = i + 1; j < argument_count; j++)
                value_destroy(&arguments[j]);

            free(arguments);
            environment_destroy(&frame->environment);
            interpreter->call_depth--;
            return 0;
        }
    }

    free(arguments);

    int success = execute_block(interpreter, body);
    int did_return = frame->has_return;

    Value *function_values = frame->return_values;
    size_t function_count = frame->return_count;

    frame->return_values = NULL;
    frame->return_count = 0;
    frame->has_return = 0;

    environment_destroy(&frame->environment);
    interpreter->call_depth--;

    if (!success) {
        value_array_destroy(function_values, function_count);
        return 0;
    }

    if (!did_return) {
        if (require_return) {
            fprintf(stderr,
                    "Runtime error: function '%s' did not return a value.\n",
                    call->value);
            return 0;
        }

        *result = value_number(0);
        return 1;
    }

    if (returned_values != NULL && returned_count != NULL) {
        *returned_values = function_values;
        *returned_count = function_count;
        return 1;
    }

    if (require_return && function_count != 1) {
        fprintf(stderr,
                "Runtime error: function '%s' returned %zu values; "
                "this expression requires exactly 1.\n",
                call->value,
                function_count);

        value_array_destroy(function_values, function_count);
        return 0;
    }

    if (function_count > 0) {
        *result = function_values[0];
        function_values[0] = value_number(0);
    } else {
        *result = value_number(0);
    }

    value_array_destroy(function_values, function_count);
    return 1;
}

static int execute_object_creation(
    Interpreter *interpreter,
    const ASTNode *creation
)
{
    const MLClass *class_definition =
        find_class(interpreter, creation->left->value);
    if (class_definition == NULL) {
        fprintf(stderr, "Runtime error: unknown class '%s'.\n",
                creation->left->value);
        return 0;
    }

    Object *object = calloc(1, sizeof(*object));
    if (object == NULL) {
        fprintf(stderr, "Runtime error: out of memory.\n");
        return 0;
    }
    object->class_declaration = class_definition->declaration;
    object->module = class_definition->module;
    environment_init(&object->fields);

    for (const ASTNode *member = class_definition->declaration->right;
         member != NULL;
         member = member->next) {
        if (member->type != AST_VARIABLE_DECLARATION)
            continue;

        Value initial;
        if (!evaluate_expression(interpreter, member->right, &initial)) {
            environment_destroy(&object->fields);
            free(object);
            return 0;
        }

        int stored = environment_set(
            &object->fields,
            member->value,
            &initial
        );
        value_destroy(&initial);
        if (!stored) {
            fprintf(stderr, "Runtime error: could not initialize field '%s'.\n",
                    member->value);
            environment_destroy(&object->fields);
            free(object);
            return 0;
        }
    }

    if (interpreter->object_count == interpreter->object_capacity) {
        size_t new_capacity = interpreter->object_capacity == 0
            ? 8 : interpreter->object_capacity * 2;
        if (new_capacity < interpreter->object_capacity ||
            new_capacity > (size_t)-1 / sizeof(Object *)) {
            fprintf(stderr, "Runtime error: too many objects.\n");
            environment_destroy(&object->fields);
            free(object);
            return 0;
        }

        Object **objects = realloc(
            interpreter->objects,
            new_capacity * sizeof(Object *)
        );
        if (objects == NULL) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            environment_destroy(&object->fields);
            free(object);
            return 0;
        }
        interpreter->objects = objects;
        interpreter->object_capacity = new_capacity;
    }

    interpreter->objects[interpreter->object_count++] = object;
    Value value = value_object(object);
    if (!environment_set(current_environment(interpreter),
                         creation->value, &value)) {
        fprintf(stderr, "Runtime error: could not store object '%s'.\n",
                creation->value);
        return 0;
    }

    const ASTNode *constructor = NULL;
    for (const ASTNode *member = class_definition->declaration->right;
         member != NULL;
         member = member->next) {
        if (member->type == AST_METHOD_DECLARATION &&
            strcmp(member->value, "constructor") == 0) {
            constructor = member;
            break;
        }
    }

    if (constructor == NULL) {
        if (creation->right != NULL) {
            fprintf(stderr,
                    "Runtime error: class '%s' has no constructor.\n",
                    class_definition->name);
            return 0;
        }
        return 1;
    }

    ASTNode receiver_node = {
        .type = AST_IDENTIFIER,
        .value = creation->value
    };

    ASTNode constructor_call = {
        .type = AST_METHOD_CALL,
        .value = "constructor",
        .left = &receiver_node,
        .right = creation->right
    };

    Value constructor_result;
    if (!invoke_method(interpreter, &constructor_call, 0,
                       &constructor_result)) {
        return 0;
    }

    value_destroy(&constructor_result);
    return 1;
}

static int invoke_method(
    Interpreter *interpreter,
    const ASTNode *method_call,
    int require_return,
    Value *result
)
{
    Value receiver_value;
    if (!evaluate_expression(interpreter, method_call->left, &receiver_value))
        return 0;
    if (receiver_value.type != VALUE_OBJECT ||
        receiver_value.as.object == NULL) {
        fprintf(stderr, "Runtime error: method calls require an object.\n");
        value_destroy(&receiver_value);
        return 0;
    }

    Object *receiver = receiver_value.as.object;
    const ASTNode *method = NULL;
    for (const ASTNode *member = receiver->class_declaration->right;
         member != NULL;
         member = member->next) {
        if (member->type == AST_METHOD_DECLARATION &&
            strcmp(member->value, method_call->value) == 0) {
            method = member;
            break;
        }
    }
    if (method == NULL) {
        fprintf(stderr, "Runtime error: class '%s' has no action '%s'.\n",
                receiver->class_declaration->value, method_call->value);
        value_destroy(&receiver_value);
        return 0;
    }

    size_t name_length =
        strlen(receiver->class_declaration->value) +
        strlen(method_call->value) + 2;
    char *qualified_name = malloc(name_length);
    if (qualified_name == NULL) {
        fprintf(stderr, "Runtime error: out of memory.\n");
        value_destroy(&receiver_value);
        return 0;
    }
    snprintf(qualified_name, name_length, "%s.%s",
             receiver->class_declaration->value, method_call->value);

    ASTNode call = {
        .type = AST_FUNCTION_CALL,
        .value = qualified_name,
        .left = method_call->right
    };
    Module *previous_module = interpreter->current_module;

    if (interpreter->call_depth == 0) {
        interpreter->current_module = receiver->module;
    }

    int success = invoke_function(
        interpreter,
        &call,
        result,
        require_return,
        NULL,
        NULL,
        (method->flags & AST_FLAG_NOSELF) ? NULL : receiver
    );

    if (interpreter->call_depth == 0) {
        interpreter->current_module = previous_module;
    }

    free(qualified_name);
    value_destroy(&receiver_value);
    return success;
}


static int execute_statement(
    Interpreter *interpreter,
    const ASTNode *node
);

static char *module_copy_string(const char *text)
{
    size_t length = strlen(text);
    char *copy = malloc(length + 1);
    if (copy != NULL)
        memcpy(copy, text, length + 1);
    return copy;
}

static char *module_read_file(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL)
        return NULL;

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }

    long length = ftell(file);
    if (length < 0 || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return NULL;
    }

    char *source = malloc((size_t)length + 1);
    if (source == NULL) {
        fclose(file);
        return NULL;
    }

    size_t count = fread(source, 1, (size_t)length, file);
    fclose(file);

    if (count != (size_t)length) {
        free(source);
        return NULL;
    }

    source[count] = '\0';
    return source;
}

static char *module_resolve_path(
    const Interpreter *interpreter,
    const char *module_name
)
{
    size_t name_length = strlen(module_name);
    char *relative = malloc(name_length + 4);
    if (relative == NULL)
        return NULL;

    for (size_t i = 0; i < name_length; i++)
        relative[i] = module_name[i] == '.' ? '/' : module_name[i];

    memcpy(relative + name_length, ".mslc", sizeof(".mslc"));

    char candidate[4096];
    FILE *test = NULL;

    if (interpreter->current_module != NULL) {
        const char *base = interpreter->current_module->path;
        const char *slash = strrchr(base, '/');

        if (slash != NULL) {
            size_t directory_length = (size_t)(slash - base + 1);
            if (directory_length + strlen(relative) < sizeof(candidate)) {
                memcpy(candidate, base, directory_length);
                strcpy(candidate + directory_length, relative);
                test = fopen(candidate, "rb");
            }
        }
    } else if (interpreter->source_path != NULL) {
        const char *slash = strrchr(interpreter->source_path, '/');

        if (slash != NULL) {
            size_t directory_length =
                (size_t)(slash - interpreter->source_path + 1);

            if (directory_length + strlen(relative) < sizeof(candidate)) {
                memcpy(candidate, interpreter->source_path, directory_length);
                strcpy(candidate + directory_length, relative);
                test = fopen(candidate, "rb");
            }
        }
    }

    if (test != NULL) {
        fclose(test);
        char *resolved = module_copy_string(candidate);
        free(relative);
        return resolved;
    }

    test = fopen(relative, "rb");
    if (test != NULL) {
        fclose(test);
        char cwd[2048];
        char *resolved = NULL;

        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            size_t needed = strlen(cwd) + strlen(relative) + 2;
            resolved = malloc(needed);
            if (resolved != NULL)
                snprintf(resolved, needed, "%s/%s", cwd, relative);
        }

        if (resolved == NULL)
            resolved = module_copy_string(relative);

        free(relative);
        return resolved;
    }

    free(relative);
    return NULL;
}

static Module *module_find(
    const Interpreter *interpreter,
    const char *path
)
{
    for (size_t i = 0; i < interpreter->module_count; i++) {
        if (strcmp(interpreter->modules[i]->path, path) == 0)
            return interpreter->modules[i];
    }
    return NULL;
}

static int module_add_export(
    Module *module,
    const char *name,
    ModuleExportKind kind
)
{
    for (size_t i = 0; i < module->export_count; i++) {
        if (strcmp(module->exports[i].name, name) == 0) {
            module->exports[i].kind = kind;
            return 1;
        }
    }

    if (module->export_count == module->export_capacity) {
        size_t capacity = module->export_capacity == 0
            ? 4 : module->export_capacity * 2;

        ModuleExport *exports = realloc(
            module->exports, capacity * sizeof(ModuleExport)
        );
        if (exports == NULL)
            return 0;

        module->exports = exports;
        module->export_capacity = capacity;
    }

    char *copy = module_copy_string(name);
    if (copy == NULL)
        return 0;

    module->exports[module->export_count].name = copy;
    module->exports[module->export_count].kind = kind;
    module->export_count++;
    return 1;
}

static const ModuleExport *module_find_export(
    const Module *module,
    const char *name
)
{
    for (size_t i = 0; i < module->export_count; i++) {
        if (strcmp(module->exports[i].name, name) == 0)
            return &module->exports[i];
    }
    return NULL;
}

static int module_register_function_alias(
    Interpreter *interpreter,
    const Function *original,
    const char *alias,
    Module *scope
)
{
    for (size_t i = 0; i < interpreter->function_count; i++) {
        Function *existing = &interpreter->functions[i];

        if (existing->scope == scope &&
            strcmp(existing->name, alias) == 0) {
            fprintf(stderr, "Runtime error: imported function '%s' already exists.\n",
                    alias);
            return 0;
        }
    }

    Function copy = *original;
    copy.name = module_copy_string(alias);
    copy.parameter_names = NULL;

    if (copy.name == NULL)
        return 0;

    if (copy.parameter_count > 0) {
        copy.parameter_names = calloc(copy.parameter_count, sizeof(char *));
        if (copy.parameter_names == NULL) {
            free(copy.name);
            return 0;
        }

        for (size_t i = 0; i < copy.parameter_count; i++) {
            copy.parameter_names[i] =
                module_copy_string(original->parameter_names[i]);

            if (copy.parameter_names[i] == NULL) {
                for (size_t j = 0; j < i; j++)
                    free(copy.parameter_names[j]);
                free(copy.parameter_names);
                free(copy.name);
                return 0;
            }
        }
    }

    if (interpreter->function_count == interpreter->function_capacity) {
        size_t capacity = interpreter->function_capacity == 0
            ? 8 : interpreter->function_capacity * 2;

        Function *functions = realloc(
            interpreter->functions, capacity * sizeof(Function)
        );
        if (functions == NULL) {
            for (size_t i = 0; i < copy.parameter_count; i++)
                free(copy.parameter_names[i]);
            free(copy.parameter_names);
            free(copy.name);
            return 0;
        }

        interpreter->functions = functions;
        interpreter->function_capacity = capacity;
    }

    copy.scope = scope;
    interpreter->functions[interpreter->function_count++] = copy;
    return 1;
}

static const Function *module_find_function(
    const Interpreter *interpreter,
    Module *module,
    const char *name
)
{
    for (size_t i = 0; i < interpreter->function_count; i++) {
        const Function *function = &interpreter->functions[i];

        if (function->module == module &&
            function->scope == module &&
            strcmp(function->name, name) == 0)
            return function;
    }
    return NULL;
}

static const MLClass *module_find_class(
    const Interpreter *interpreter,
    Module *module,
    const char *name
)
{
    for (size_t i = 0; i < interpreter->class_count; i++) {
        const MLClass *class_definition = &interpreter->classes[i];

        if (class_definition->module == module &&
            class_definition->scope == module &&
            strcmp(class_definition->name, name) == 0)
            return class_definition;
    }
    return NULL;
}

static int module_register_class_alias(
    Interpreter *interpreter,
    const MLClass *original,
    const char *alias,
    Module *scope
)
{
    for (size_t i = 0; i < interpreter->class_count; i++) {
        if (interpreter->classes[i].scope == scope &&
            strcmp(interpreter->classes[i].name, alias) == 0) {
            fprintf(stderr, "Runtime error: imported class '%s' already exists.\n",
                    alias);
            return 0;
        }
    }

    if (interpreter->class_count == interpreter->class_capacity) {
        size_t capacity = interpreter->class_capacity == 0
            ? 4 : interpreter->class_capacity * 2;

        MLClass *classes = realloc(
            interpreter->classes, capacity * sizeof(MLClass)
        );
        if (classes == NULL)
            return 0;

        interpreter->classes = classes;
        interpreter->class_capacity = capacity;
    }

    char *copy = module_copy_string(alias);
    if (copy == NULL)
        return 0;

    MLClass imported = *original;
    imported.name = copy;
    imported.scope = scope;
    interpreter->classes[interpreter->class_count++] = imported;

    for (const ASTNode *member = original->declaration->right;
         member != NULL;
         member = member->next) {
        if (member->type != AST_METHOD_DECLARATION)
            continue;

        size_t length = strlen(original->declaration->value) +
                        strlen(member->value) + 2;
        char *method_name = malloc(length);
        if (method_name == NULL)
            return 0;

        snprintf(method_name, length, "%s.%s",
                 original->declaration->value, member->value);

        const Function *method =
            module_find_function(interpreter, original->module, method_name);

        int success = method != NULL &&
            module_register_function_alias(
                interpreter, method, method_name, scope
            );

        free(method_name);

        if (!success)
            return 0;
    }

    return 1;
}

static Module *module_load(
    Interpreter *interpreter,
    const char *module_name
)
{
    char *path = module_resolve_path(interpreter, module_name);
    if (path == NULL) {
        fprintf(stderr, "Runtime error: module '%s' could not be found.\n",
                module_name);
        return NULL;
    }

    Module *cached = module_find(interpreter, path);
    if (cached != NULL) {
        if (cached->state == MODULE_LOADING) {
            fprintf(stderr, "Runtime error: circular import involving '%s'.\n",
                    module_name);
            free(path);
            return NULL;
        }

        free(path);
        return cached;
    }

    char *source = module_read_file(path);
    if (source == NULL) {
        fprintf(stderr, "Runtime error: could not read module '%s'.\n",
                path);
        free(path);
        return NULL;
    }

    Parser parser;
    parser_init(&parser, source);
    ASTNode *program = parser_parse(&parser);
    parser_destroy(&parser);

    if (program == NULL) {
        fprintf(stderr, "Runtime error: could not parse module '%s'.\n",
                path);
        free(path);
        free(source);
        return NULL;
    }

    Module *module = calloc(1, sizeof(Module));
    if (module == NULL) {
        ast_free(program);
        free(path);
        free(source);
        return NULL;
    }

    module->path = path;
    module->name = module_copy_string(module_name);
    module->source = source;
    module->program = program;
    module->state = MODULE_LOADING;
    environment_init(&module->environment);
    module->environment.parent = &interpreter->environment;

    if (module->name == NULL) {
        environment_destroy(&module->environment);
        ast_free(program);
        free(source);
        free(path);
        free(module);
        return NULL;
    }

    if (interpreter->module_count == interpreter->module_capacity) {
        size_t capacity = interpreter->module_capacity == 0
            ? 4 : interpreter->module_capacity * 2;

        Module **modules = realloc(
            interpreter->modules, capacity * sizeof(Module *)
        );
        if (modules == NULL) {
            environment_destroy(&module->environment);
            ast_free(program);
            free(module->name);
            free(source);
            free(path);
            free(module);
            return NULL;
        }

        interpreter->modules = modules;
        interpreter->module_capacity = capacity;
    }

    interpreter->modules[interpreter->module_count++] = module;

    Module *previous_module = interpreter->current_module;
    char *previous_path = interpreter->source_path;
    interpreter->current_module = module;
    interpreter->source_path = module_copy_string(module->path);

    int success = interpreter->source_path != NULL &&
                  execute_block(interpreter, module->program);

    free(interpreter->source_path);
    interpreter->source_path = previous_path;
    interpreter->current_module = previous_module;

    if (!success) {
        module->state = MODULE_LOADING;
        return NULL;
    }

    module->state = MODULE_LOADED;
    return module;
}

static int module_import_one(
    Interpreter *interpreter,
    Module *module,
    const ASTNode *item
)
{
    const char *name = item->value;
    const char *alias = item->left != NULL ? item->left->value : name;
    const ModuleExport *exported = module_find_export(module, name);

    if (exported == NULL) {
        fprintf(stderr, "Runtime error: module '%s' does not export '%s'.\n",
                module->name, name);
        return 0;
    }

    Module *scope = current_module_scope(interpreter);

    if (exported->kind == MODULE_EXPORT_FUNCTION) {
        const Function *function =
            module_find_function(interpreter, module, name);

        if (function == NULL ||
            !module_register_function_alias(
                interpreter, function, alias, scope)) {
            fprintf(stderr, "Runtime error: could not import function '%s'.\n",
                    name);
            return 0;
        }

        return 1;
    }

    if (exported->kind == MODULE_EXPORT_CLASS) {
        const MLClass *class_definition =
            module_find_class(interpreter, module, name);

        if (class_definition == NULL ||
            !module_register_class_alias(
                interpreter, class_definition, alias, scope)) {
            fprintf(stderr, "Runtime error: could not import class '%s'.\n",
                    name);
            return 0;
        }

        return 1;
    }

    Value value;
    if (!environment_get(&module->environment, name, &value)) {
        fprintf(stderr, "Runtime error: exported variable '%s' is unavailable.\n",
                name);
        return 0;
    }

    int stored = environment_set(current_environment(interpreter), alias, &value);
    value_destroy(&value);

    if (!stored)
        fprintf(stderr, "Runtime error: could not import variable '%s'.\n", name);

    return stored;
}

static int execute_import(
    Interpreter *interpreter,
    const ASTNode *node
)
{
    Module *module = module_load(interpreter, node->value);
    if (module == NULL)
        return 0;

    for (const ASTNode *item = node->left; item != NULL; item = item->next) {
        if (strcmp(item->value, "*") == 0) {
            for (size_t i = 0; i < module->export_count; i++) {
                ASTNode imported = {
                    .type = AST_IDENTIFIER,
                    .value = module->exports[i].name
                };

                if (!module_import_one(interpreter, module, &imported))
                    return 0;
            }
        } else if (!module_import_one(interpreter, module, item)) {
            return 0;
        }
    }

    return 1;
}

static int execute_export(
    Interpreter *interpreter,
    const ASTNode *node
)
{
    if (interpreter->current_module == NULL) {
        fprintf(stderr, "Runtime error: export can only be used inside a module.\n");
        return 0;
    }

    const ASTNode *declaration = node->left;
    if (declaration == NULL)
        return 0;

    if (!execute_statement(interpreter, declaration))
        return 0;

    ModuleExportKind kind;

    if (declaration->type == AST_FUNCTION_DECLARATION)
        kind = MODULE_EXPORT_FUNCTION;
    else if (declaration->type == AST_CLASS_DECLARATION)
        kind = MODULE_EXPORT_CLASS;
    else if (declaration->type == AST_VARIABLE_DECLARATION)
        kind = MODULE_EXPORT_VARIABLE;
    else
        return 0;

    if (!module_add_export(
            interpreter->current_module, declaration->value, kind)) {
        fprintf(stderr, "Runtime error: could not register module export.\n");
        return 0;
    }

    return 1;
}

static int execute_statement(
    Interpreter *interpreter,
    const ASTNode *node
)
{
    Value value;

    if (node->type == AST_IMPORT)
        return execute_import(interpreter, node);

    if (node->type == AST_EXPORT)
        return execute_export(interpreter, node);

    if (node->type == AST_FUNCTION_DECLARATION) {
        if (!register_function(
                interpreter,
                node->value,
                node->left,
                node->right)) {
            fprintf(stderr,
                    "Runtime error: could not register function '%s'.\n",
                    node->value);
            return 0;
        }

        return 1;
    }

    if (node->type == AST_CLASS_DECLARATION) {
        if (!register_class(interpreter, node)) {
            fprintf(stderr,
                    "Runtime error: could not register class '%s'.\n",
                    node->value);
            return 0;
        }
        return 1;
    }

    if (node->type == AST_OBJECT_CREATION)
        return execute_object_creation(interpreter, node);

    if (node->type == AST_METHOD_CALL) {
        if (!invoke_method(interpreter, node, 0, &value))
            return 0;
        value_destroy(&value);
        return 1;
    }

    if (node->type == AST_MEMBER_ASSIGNMENT) {
        Value receiver;
        Value assigned;
        const ASTNode *member = node->left;

        if (!evaluate_expression(interpreter, member->left, &receiver))
            return 0;
        if (receiver.type != VALUE_OBJECT || receiver.as.object == NULL) {
            fprintf(stderr,
                    "Runtime error: member assignment requires an object.\n");
            value_destroy(&receiver);
            return 0;
        }
        if (!evaluate_expression(interpreter, node->right, &assigned)) {
            value_destroy(&receiver);
            return 0;
        }

        int stored = environment_set(
            &receiver.as.object->fields,
            member->value,
            &assigned
        );
        value_destroy(&assigned);
        value_destroy(&receiver);
        if (!stored)
            fprintf(stderr, "Runtime error: could not update member '%s'.\n",
                    member->value);
        return stored;
    }

    if (node->type == AST_FUNCTION_CALL) {
        if (!invoke_function(
                interpreter, node, &value, 0, NULL, NULL, NULL))
            return 0;

        value_destroy(&value);
        return 1;
    }

    if (node->type == AST_BREAK) {
        if (interpreter->loop_depth == 0) {
            fprintf(stderr,
                    "Runtime error: break used outside a loop.\n");
            return 0;
        }

        interpreter->break_requested = 1;
        return 1;
    }

    if (node->type == AST_CONTINUE) {
        if (interpreter->loop_depth == 0) {
            fprintf(stderr,
                    "Runtime error: continue used outside a loop.\n");
            return 0;
        }

        interpreter->continue_requested = 1;
        return 1;
    }

    if (node->type == AST_RETURN) {
        if (interpreter->call_depth == 0) {
            fprintf(stderr, "Runtime error: return used outside a function.\n");
            return 0;
        }

        size_t return_count = 0;

        for (const ASTNode *item = node->left;
             item != NULL;
             item = item->next) {
            return_count++;
        }

        if (return_count == 0) {
            CallFrame *frame =
                &interpreter->call_stack[interpreter->call_depth - 1];

            value_array_destroy(frame->return_values, frame->return_count);

            frame->return_values = NULL;
            frame->return_count = 0;
            frame->has_return = 1;

            return 1;
        }

        Value *values = calloc(return_count, sizeof(Value));

        if (values == NULL) {
            fprintf(stderr, "Runtime error: out of memory.\n");
            return 0;
        }

        size_t index = 0;

        for (const ASTNode *item = node->left;
             item != NULL;
             item = item->next) {
            if (!evaluate_expression(interpreter, item, &values[index])) {
                value_array_destroy(values, index);
                return 0;
            }

            index++;
        }

        CallFrame *frame =
            &interpreter->call_stack[interpreter->call_depth - 1];

        value_array_destroy(frame->return_values, frame->return_count);

        frame->return_values = values;
        frame->return_count = return_count;
        frame->has_return = 1;

        return 1;
    }

    if (node->type == AST_VARIABLE_DECLARATION) {
        if (node->left != NULL) {
            if (node->right == NULL ||
                node->right->type != AST_FUNCTION_CALL) {
                fprintf(stderr,
                        "Runtime error: multiple variables require a function call.\n");
                return 0;
            }

            size_t name_count = 1;

            for (const ASTNode *name = node->left;
                 name != NULL;
                 name = name->next) {
                name_count++;
            }

            Value *values = NULL;
            size_t value_count = 0;
            Value unused_result = value_number(0);

            if (!invoke_function(
                    interpreter,
                    node->right,
                    &unused_result,
                    1,
                    &values,
                    &value_count,
                    NULL)) {
                return 0;
            }

            if (name_count != value_count) {
                fprintf(stderr,
                        "Runtime error: variable count is %zu, "
                        "but function returned %zu value(s).\n",
                        name_count,
                        value_count);

                value_array_destroy(values, value_count);
                return 0;
            }

            int stored = environment_set(
                current_environment(interpreter),
                node->value,
                &values[0]
            );

            for (size_t i = 0; stored && i < name_count - 1; i++) {
                const ASTNode *name = node->left;

                for (size_t j = 0; j < i; j++)
                    name = name->next;

                stored = environment_set(
                    current_environment(interpreter),
                    name->value,
                    &values[i + 1]
                );
            }

            value_array_destroy(values, value_count);

            if (!stored)
                fprintf(stderr, "Runtime error: could not store variables.\n");

            return stored;
        }

        if (!evaluate_expression(interpreter, node->right, &value))
            return 0;

        int success = environment_set(
            current_environment(interpreter),
            node->value,
            &value
        );

        value_destroy(&value);

        if (!success)
            fprintf(stderr, "Runtime error: could not store variable.\n");

        return success;
    }

    if (node->type == AST_SHOW) {
        if (!evaluate_expression(interpreter, node->left, &value))
            return 0;

        switch (value.type) {
            case VALUE_NUMBER:
                printf("%.15g\n", value.as.number);
                break;

            case VALUE_STRING:
                printf("%s\n", value.as.string);
                break;

            case VALUE_BOOLEAN:
                printf("%s\n", value.as.boolean ? "true" : "false");
                break;

            case VALUE_OBJECT:
                printf("<%s object>\n",
                       value.as.object->class_declaration->value);
                break;
        }

        value_destroy(&value);
        return 1;
    }

    if (node->type == AST_IF) {
        if (!evaluate_expression(interpreter, node->left, &value))
            return 0;

        if (value.type != VALUE_BOOLEAN) {
            fprintf(stderr,
                    "Runtime error: if condition must be boolean.\n");
            value_destroy(&value);
            return 0;
        }

        int condition = value.as.boolean;
        value_destroy(&value);

        if (condition)
            return execute_block(interpreter, node->right);

        return execute_block(interpreter, node->else_branch);
    }

    if (node->type == AST_REPEAT) {
        if (!evaluate_expression(interpreter, node->left, &value))
            return 0;

        if (value.type != VALUE_NUMBER) {
            fprintf(stderr,
                    "Runtime error: repeat count must be a number.\n");
            value_destroy(&value);
            return 0;
        }

        double count = value.as.number;
        value_destroy(&value);

        if (count < 0 ||
            count > ML_MAX_LOOP_ITERATIONS ||
            floor(count) != count) {
            fprintf(stderr,
                    "Runtime error: repeat count must be a whole number "
                    "between 0 and 1000000.\n");
            return 0;
        }

        interpreter->loop_depth++;

        for (unsigned long i = 0;
             i < (unsigned long)count;
             i++) {
            if (!execute_block(interpreter, node->right)) {
                interpreter->loop_depth--;
                return 0;
            }

            if (interpreter->break_requested) {
                interpreter->break_requested = 0;
                break;
            }

            if (interpreter->continue_requested) {
                interpreter->continue_requested = 0;
                continue;
            }
        }

        interpreter->loop_depth--;
        return 1;
    }

    if (node->type == AST_WHILE) {
        unsigned long iterations = 0;

        interpreter->loop_depth++;

        for (;;) {
            if (!evaluate_expression(interpreter, node->left, &value)) {
                interpreter->loop_depth--;
                return 0;
            }

            if (value.type != VALUE_BOOLEAN) {
                fprintf(stderr,
                        "Runtime error: while condition must be boolean.\n");
                value_destroy(&value);
                interpreter->loop_depth--;
                return 0;
            }

            int condition = value.as.boolean;
            value_destroy(&value);

            if (!condition)
                break;

            if (iterations >= ML_MAX_LOOP_ITERATIONS) {
                fprintf(stderr,
                        "Runtime error: while loop exceeded "
                        "1000000 iterations.\n");
                interpreter->loop_depth--;
                return 0;
            }

            iterations++;

            if (!execute_block(interpreter, node->right)) {
                interpreter->loop_depth--;
                return 0;
            }

            if (interpreter->break_requested) {
                interpreter->break_requested = 0;
                break;
            }

            if (interpreter->continue_requested) {
                interpreter->continue_requested = 0;
                continue;
            }

            if (interpreter->call_depth > 0 &&
                interpreter->call_stack[
                    interpreter->call_depth - 1
                ].has_return) {
                break;
            }
        }

        interpreter->loop_depth--;
        return 1;
    }

    fprintf(stderr, "Runtime error: unsupported statement.\n");
    return 0;
}

static int execute_block(
    Interpreter *interpreter,
    const ASTNode *program
)
{
    for (const ASTNode *node = program;
         node != NULL &&
         (interpreter->call_depth == 0 ||
          !interpreter->call_stack[interpreter->call_depth - 1].has_return) &&
         !interpreter->break_requested &&
         !interpreter->continue_requested;
         node = node->next) {

        if (!execute_statement(interpreter, node))
            return 0;
    }

    return 1;
}

void interpreter_init(Interpreter *interpreter)
{
    environment_init(&interpreter->environment);

    interpreter->modules = NULL;
    interpreter->module_count = 0;
    interpreter->module_capacity = 0;
    interpreter->current_module = NULL;
    interpreter->source_path = NULL;

    interpreter->functions = NULL;
    interpreter->function_count = 0;
    interpreter->function_capacity = 0;

    interpreter->classes = NULL;
    interpreter->class_count = 0;
    interpreter->class_capacity = 0;

    interpreter->objects = NULL;
    interpreter->object_count = 0;
    interpreter->object_capacity = 0;

    interpreter->call_depth = 0;
    interpreter->loop_depth = 0;
    interpreter->break_requested = 0;
    interpreter->continue_requested = 0;
    interpreter->failed = 0;
}

void interpreter_destroy(Interpreter *interpreter)
{
    while (interpreter->call_depth > 0) {
        CallFrame *frame =
            &interpreter->call_stack[interpreter->call_depth - 1];

        value_array_destroy(frame->return_values, frame->return_count);
        frame->return_values = NULL;
        frame->return_count = 0;
        environment_destroy(&frame->environment);
        interpreter->call_depth--;
    }

    environment_destroy(&interpreter->environment);
    free(interpreter->source_path);
    interpreter->source_path = NULL;

    for (size_t i = 0; i < interpreter->object_count; i++) {
        environment_destroy(&interpreter->objects[i]->fields);
        free(interpreter->objects[i]);
    }
    free(interpreter->objects);
    interpreter->objects = NULL;
    interpreter->object_count = 0;
    interpreter->object_capacity = 0;

    for (size_t i = 0; i < interpreter->class_count; i++)
        free(interpreter->classes[i].name);
    free(interpreter->classes);
    interpreter->classes = NULL;
    interpreter->class_count = 0;
    interpreter->class_capacity = 0;

    for (size_t i = 0; i < interpreter->function_count; i++) {
        Function *function = &interpreter->functions[i];

        free(function->name);

        for (size_t j = 0; j < function->parameter_count; j++)
            free(function->parameter_names[j]);

        free(function->parameter_names);
    }

    free(interpreter->functions);

    interpreter->functions = NULL;
    interpreter->function_count = 0;
    interpreter->function_capacity = 0;

    for (size_t i = 0; i < interpreter->module_count; i++) {
        Module *module = interpreter->modules[i];

        environment_destroy(&module->environment);

        for (size_t j = 0; j < module->export_count; j++)
            free(module->exports[j].name);

        free(module->exports);
        ast_free(module->program);
        free(module->source);
        free(module->path);
        free(module->name);
        free(module);
    }

    free(interpreter->modules);
    interpreter->modules = NULL;
    interpreter->module_count = 0;
    interpreter->module_capacity = 0;
    interpreter->current_module = NULL;
}

int interpreter_execute(
    Interpreter *interpreter,
    const ASTNode *program
)
{
    int success = execute_block(interpreter, program);

    if (!success)
        interpreter->failed = 1;

    return success;
}

void interpreter_set_source_path(Interpreter *interpreter, const char *path)
{
    if (interpreter == NULL || path == NULL)
        return;

    size_t length = strlen(path);
    char *copy = malloc(length + 1);

    if (copy == NULL)
        return;

    memcpy(copy, path, length + 1);
    free(interpreter->source_path);
    interpreter->source_path = copy;
}
