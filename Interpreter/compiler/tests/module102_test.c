#include "interpreter.h"
#include "parser.h"

#include <stdio.h>
#include <string.h>

static int run_case(
    const char *name,
    const char *source,
    int expected_success
)
{
    Parser parser;
    parser_init(&parser, source);

    ASTNode *program = parser_parse(&parser);
    parser_destroy(&parser);

    if (program == NULL) {
        if (!expected_success) {
            printf("PASS: %s\n", name);
            return 1;
        }

        fprintf(stderr, "FAIL: %s (parsing failed)\n", name);
        return 0;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);

    if (success == expected_success) {
        printf("PASS: %s\n", name);
        return 1;
    }

    fprintf(stderr, "FAIL: %s\n", name);
    return 0;
}

static int check_number(
    const Interpreter *interpreter,
    const char *name,
    double expected
)
{
    Value value;

    if (!environment_get(&interpreter->environment, name, &value))
        return 0;

    int correct =
        value.type == VALUE_NUMBER &&
        value.as.number == expected;

    value_destroy(&value);
    return correct;
}

int main(void)
{
    int passed = 0;
    int failed = 0;

    const char *valid_classes =
        "create a class called Counter\n"
        "    remember value as 0\n"
        "    action add\n"
        "        receive amount\n"
        "        set this.value to this.value + amount\n"
        "    end\n"
        "    action get\n"
        "        return this.value\n"
        "    end\n"
        "end\n"
        "\n"
        "create an object from Counter called first\n"
        "create an object from Counter called second\n"
        "tell first to add with 10\n"
        "tell second to add with 20\n"
        "tell first to add with 5\n"
        "remember first_value as first.value\n"
        "remember second_value as second.value\n"
        "remember returned_value as tell first to get\n";

    Parser parser;
    parser_init(&parser, valid_classes);

    ASTNode *program = parser_parse(&parser);
    parser_destroy(&parser);

    if (program == NULL) {
        fprintf(stderr, "FAIL: class behavior (parsing failed)\n");
        failed++;
    } else {
        Interpreter interpreter;
        interpreter_init(&interpreter);

        int success = interpreter_execute(&interpreter, program);

        if (success &&
            check_number(&interpreter, "first_value", 15) &&
            check_number(&interpreter, "second_value", 20) &&
            check_number(&interpreter, "returned_value", 15)) {
            printf("PASS: independent objects and method return values\n");
            passed++;
        } else {
            fprintf(stderr,
                    "FAIL: independent objects and method return values\n");
            failed++;
        }

        interpreter_destroy(&interpreter);
        ast_free(program);
    }

    const char *wrong_arguments =
        "create a class called Calculator\n"
        "    remember value as 0\n"
        "    action add\n"
        "        receive amount\n"
        "        set this.value to this.value + amount\n"
        "    end\n"
        "end\n"
        "create an object from Calculator called calc\n"
        "tell calc to add\n";

    if (run_case(
            "method argument count validation",
            wrong_arguments,
            0))
        passed++;
    else
        failed++;

    const char *missing_method =
        "create a class called Empty\n"
        "    remember value as 0\n"
        "end\n"
        "create an object from Empty called item\n"
        "tell item to missing\n";

    if (run_case(
            "missing method rejection",
            missing_method,
            0))
        passed++;
    else
        failed++;

    const char *duplicate_methods =
        "create a class called Duplicate\n"
        "    action run\n"
        "        show 1\n"
        "    end\n"
        "    action run\n"
        "        show 2\n"
        "    end\n"
        "end\n";

    if (run_case(
            "duplicate method rejection",
            duplicate_methods,
            0))
        passed++;
    else
        failed++;

    const char *unknown_class =
        "create an object from Unknown called item\n";

    if (run_case(
            "unknown class rejection",
            unknown_class,
            0))
        passed++;
    else
        failed++;

    printf("\n========== MODULE 102 SUMMARY ==========\n");
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);

    return failed == 0 ? 0 : 1;
}
