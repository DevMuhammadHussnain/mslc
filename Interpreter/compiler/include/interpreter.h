#ifndef ML_INTERPRETER_H
#define ML_INTERPRETER_H

#include "ast.h"
#include "environment.h"

#include <stddef.h>

#define ML_MAX_CALL_DEPTH 256

typedef struct Module Module;

typedef struct {
    char *name;
    char **parameter_names;
    size_t parameter_count;
    const ASTNode *body;
    Module *module;
    Module *scope;
} Function;

typedef struct {
    Environment environment;
    int has_return;
    Value *return_values;
    size_t return_count;
    Module *module;
} CallFrame;

typedef struct {
    char *name;
    const ASTNode *declaration;
    Module *module;
    Module *scope;
} MLClass;


typedef enum {
    MODULE_LOADING,
    MODULE_LOADED
} ModuleState;

typedef enum {
    MODULE_EXPORT_FUNCTION,
    MODULE_EXPORT_VARIABLE,
    MODULE_EXPORT_CLASS
} ModuleExportKind;

typedef struct {
    char *name;
    ModuleExportKind kind;
} ModuleExport;

struct Module {
    char *path;
    char *name;
    char *source;
    ASTNode *program;

    Environment environment;

    ModuleExport *exports;
    size_t export_count;
    size_t export_capacity;

    ModuleState state;
};

typedef struct Object {
    const ASTNode *class_declaration;
    Module *module;
    Environment fields;
} Object;

typedef struct {
    Environment environment;

    Module **modules;
    size_t module_count;
    size_t module_capacity;
    Module *current_module;
    char *source_path;

    Function *functions;
    size_t function_count;
    size_t function_capacity;

    MLClass *classes;
    size_t class_count;
    size_t class_capacity;

    Object **objects;
    size_t object_count;
    size_t object_capacity;

    CallFrame call_stack[ML_MAX_CALL_DEPTH];
    size_t call_depth;

    int loop_depth;
    int break_requested;
    int continue_requested;

    int failed;
} Interpreter;

void interpreter_init(Interpreter *interpreter);
void interpreter_destroy(Interpreter *interpreter);
void interpreter_set_source_path(Interpreter *interpreter, const char *path);

int interpreter_execute(
    Interpreter *interpreter,
    const ASTNode *program
);

#endif
