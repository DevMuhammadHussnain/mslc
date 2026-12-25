#ifndef ML_ENVIRONMENT_H
#define ML_ENVIRONMENT_H

#include <stddef.h>

struct Object;

typedef enum {
    VALUE_NUMBER,
    VALUE_STRING,
    VALUE_BOOLEAN,
    VALUE_OBJECT
} ValueType;

typedef struct {
    ValueType type;

    union {
        double number;
        char *string;
        int boolean;
        struct Object *object;
    } as;
} Value;

typedef struct {
    char *name;
    Value value;
} Variable;

typedef struct Environment {
    Variable *variables;
    size_t count;
    size_t capacity;
    struct Environment *parent;
} Environment;

Value value_number(double number);
Value value_boolean(int boolean);
Value value_object(struct Object *object);
int value_string(Value *value, const char *string);
int value_copy(Value *destination, const Value *source);
void value_destroy(Value *value);

void environment_init(Environment *environment);
void environment_destroy(Environment *environment);

int environment_set(
    Environment *environment,
    const char *name,
    const Value *value
);

int environment_get(
    const Environment *environment,
    const char *name,
    Value *result
);

#endif
