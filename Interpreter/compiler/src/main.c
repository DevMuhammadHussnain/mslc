#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "ast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_file(const char *filename)
{
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        fprintf(stderr, "MLSC Error: Cannot open file '%s'.\n", filename);
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fprintf(stderr, "MLSC Error: Cannot read file '%s'.\n", filename);
        fclose(file);
        return NULL;
    }

    long length = ftell(file);

    if (length < 0) {
        fprintf(stderr, "MLSC Error: Cannot determine file size.\n");
        fclose(file);
        return NULL;
    }

    rewind(file);

    char *source = malloc((size_t)length + 1);

    if (source == NULL) {
        fprintf(stderr, "MLSC Error: Memory allocation failed.\n");
        fclose(file);
        return NULL;
    }

    size_t bytes_read = fread(source, 1, (size_t)length, file);

    if (bytes_read != (size_t)length) {
        fprintf(stderr, "MLSC Error: Failed to read complete file.\n");
        free(source);
        fclose(file);
        return NULL;
    }

    source[bytes_read] = '\0';
    fclose(file);

    return source;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "ML Programming Language Compiler\n");
        fprintf(stderr, "Usage: mlsc <filename.mslc>\n");
        return 1;
    }

    const char *filename = argv[1];
    const char *extension = strrchr(filename, '.');

    if (extension == NULL || strcmp(extension, ".mslc") != 0) {
        fprintf(stderr, "MLSC Error: Only .mslc files are supported.\n");
        return 1;
    }

    char *source = read_file(filename);

    if (source == NULL) {
        return 1;
    }

    Parser parser;
    parser_init(&parser, source);
    parser_set_source_name(&parser, filename);

    ASTNode *program = parser_parse(&parser);
    parser_destroy(&parser);

    if (program == NULL) {
        free(source);
        return 1;
    }

    Interpreter interpreter;
    interpreter_init(&interpreter);

    interpreter_set_source_path(&interpreter, filename);
    int success = interpreter_execute(&interpreter, program);

    interpreter_destroy(&interpreter);
    ast_free(program);
    free(source);

    return success ? 0 : 1;
}
