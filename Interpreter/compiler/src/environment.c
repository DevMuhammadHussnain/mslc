#include "environment.h"

#include <stdlib.h>
#include <string.h>

static char *copy_string(const char *source)
{
    size_t length = strlen(source);
    char *copy = malloc(length + 1);

    if (copy != NULL) {
        memcpy(copy, source, length + 1);
    }

    return copy;
}

Value value_number(double number)
{
    Value value;
    value.type = VALUE_NUMBER;
    value.as.number = number;
    return value;
}

Value value_boolean(int boolean)
{
    Value value;
    value.type = VALUE_BOOLEAN;
    value.as.boolean = boolean != 0;
    return value;
}

Value value_object(struct Object *object)
{
    Value value;
    value.type = VALUE_OBJECT;
    value.as.object = object;
    return value;
}

int value_string(Value *value, const char *string)
{
    value->type = VALUE_STRING;
    value->as.string = copy_string(string);
    return value->as.string != NULL;
}

int value_copy(Value *destination, const Value *source)
{
    destination->type = source->type;

    switch (source->type) {
        case VALUE_NUMBER:
            destination->as.number = source->as.number;
            return 1;

        case VALUE_BOOLEAN:
            destination->as.boolean = source->as.boolean;
            return 1;

        case VALUE_STRING:
            destination->as.string = copy_string(source->as.string);
            return destination->as.string != NULL;

        case VALUE_OBJECT:
            destination->as.object = source->as.object;
            return 1;
    }

    return 0;
}

void value_destroy(Value *value)
{
    if (value == NULL) return;

    if (value->type == VALUE_STRING) {
        free(value->as.string);
    }

    value->type = VALUE_NUMBER;
    value->as.number = 0;
}

void environment_init(Environment *environment)
{
    environment->variables = NULL;
    environment->count = 0;
    environment->capacity = 0;
    environment->parent = NULL;
}

void environment_destroy(Environment *environment)
{
    for (size_t i = 0; i < environment->count; i++) {
        free(environment->variables[i].name);
        value_destroy(&environment->variables[i].value);
    }

    free(environment->variables);

    environment->variables = NULL;
    environment->count = 0;
    environment->capacity = 0;
    environment->parent = NULL;
}

int environment_set(
    Environment *environment,
    const char *name,
    const Value *value
)
{
    Value copied;

    if (!value_copy(&copied, value)) {
        return 0;
    }

    /* Always store or update in the current environment. */
    for (size_t i = 0; i < environment->count; i++) {
        if (strcmp(environment->variables[i].name, name) == 0) {
            value_destroy(&environment->variables[i].value);
            environment->variables[i].value = copied;
            return 1;
        }
    }

    if (environment->count == environment->capacity) {
        size_t new_capacity =
            environment->capacity == 0
                ? 8
                : environment->capacity * 2;

        if (new_capacity < environment->capacity ||
            new_capacity > (size_t)-1 / sizeof(Variable)) {
            value_destroy(&copied);
            return 0;
        }

        Variable *new_variables = realloc(
            environment->variables,
            new_capacity * sizeof(Variable)
        );

        if (new_variables == NULL) {
            value_destroy(&copied);
            return 0;
        }

        environment->variables = new_variables;
        environment->capacity = new_capacity;
    }

    char *copied_name = copy_string(name);

    if (copied_name == NULL) {
        value_destroy(&copied);
        return 0;
    }

    environment->variables[environment->count].name = copied_name;
    environment->variables[environment->count].value = copied;
    environment->count++;

    return 1;
}

int environment_get(
    const Environment *environment,
    const char *name,
    Value *result
)
{
    for (size_t i = 0; i < environment->count; i++) {
        if (strcmp(environment->variables[i].name, name) == 0) {
            return value_copy(result, &environment->variables[i].value);
        }
    }

    /* If not found locally, search the parent environment. */
    if (environment->parent != NULL) {
        return environment_get(environment->parent, name, result);
    }

    return 0;
}
