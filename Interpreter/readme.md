# MSLC Interpreter

The interpreter directory contains the C99 implementation of **MSLC**: a small English-like programming language, module system, and tree-walking interpreter.

This component turns `.mslc` source into tokens, parses those tokens into an AST, evaluates the AST, and reports parser or runtime failures. It is primarily intended for learning, experimentation, and language implementation exercises.

## Contents

- [Architecture](#architecture)
- [Requirements](#requirements)
- [Build](#build)
- [Run](#run)
- [Command-Line Interface](#command-line-interface)
- [Language Syntax](#language-syntax)
- [Variables and Types](#variables-and-types)
- [Expressions](#expressions)
- [Functions](#functions)
- [Classes and Objects](#classes-and-objects)
- [Modules and Imports](#modules-and-imports)
- [Interactive Input](#interactive-input)
- [Built-ins](#built-ins)
- [Error Handling](#error-handling)
- [Tests](#tests)
- [Project Structure](#project-structure)
- [Development Guide](#development-guide)
- [Limitations](#limitations)

## Architecture

The execution pipeline is:

```text
.mslc source
  -> lexer
  -> tokens
  -> recursive-descent parser
  -> AST
  -> tree-walking interpreter
  -> result / output / error
```

### Components

| Component | Source | Responsibility |
| --- | --- | --- |
| CLI | `compiler/src/main.c` | Reads arguments and source files, runs parse and execute phases |
| Lexer | `compiler/src/lexer.c` | Converts source text to tokens and tracks source positions |
| AST | `compiler/src/ast.c` | Creates and frees the language syntax tree |
| Parser | `compiler/src/parser.c` | Validates grammar and constructs AST nodes |
| Environment | `compiler/src/environment.c` | Stores variables and runtime values |
| Interpreter | `compiler/src/interpreter.c` | Executes AST nodes, calls, loops, modules, classes, and built-ins |

Public interfaces are in `compiler/include/`.

## Requirements

- Linux or macOS
- `clang` or `gcc`
- `make`
- C99-compatible compiler
- Standard C library
- `libm` for mathematics

Verify tools:

```bash
cc --version
make --version
```

The Makefile defaults to `clang`. Use GCC without changing source files:

```bash
make CC=gcc
```

## Build

From this directory:

```bash
make
```

This creates `build/mlsc`.

Useful targets:

```bash
make build       # Create build directory
make             # Build build/mlsc
make test        # Build and run module regression tests
make clean       # Remove generated interpreter and test executables
make install     # Install ~/.local/bin/mlsc as a symlink
```

To clean and rebuild:

```bash
make clean && make
```

## Run

Create a program:

```bash
cat > hello.mslc <<'EOF'
show "Hello from MSLC"
EOF
```

Run it:

```bash
./build/mlsc hello.mslc
```

Installed use:

```bash
make install
mlsc hello.mslc
```

## Command-Line Interface

```text
Usage: mlsc <filename.mslc>
```

Exit status:

- `0` - successful parse and execution
- `1` - usage, file, parse, or runtime error

The CLI requires exactly one argument and rejects filenames that do not end in `.mslc`.

## Language Syntax

MSLC is newline-sensitive and uses `end` to close most blocks. Lines beginning with `#` are comments.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-001.svg)

<details>
<summary>View/copy source</summary>

```mslc
# comment
show "MSLC"
```

</details>
<!-- mslc-svg:end -->

### Output

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-002.svg)

<details>
<summary>View/copy source</summary>

```mslc
show 10
show "text"
show true
```

</details>
<!-- mslc-svg:end -->

### Variables

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-003.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember name as "Ada"
remember count as 1
remember count as count + 1
```

</details>
<!-- mslc-svg:end -->

Multiple declarations are accepted on one line:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-004.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember first as 10, second as 20
```

</details>
<!-- mslc-svg:end -->

Multiple assignment values may also come from a function return:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-005.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember first, second as call divide with 10, 3
```

</details>
<!-- mslc-svg:end -->

### Conditions

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-006.svg)

<details>
<summary>View/copy source</summary>

```mslc
if score is greater than 90 then
    show "Excellent"
otherwise
    show "Keep practicing"
end
```

</details>
<!-- mslc-svg:end -->

Nested conditions are supported.

### Counted Loops

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-007.svg)

<details>
<summary>View/copy source</summary>

```mslc
repeat 5 times
    show "iteration"
end
```

</details>
<!-- mslc-svg:end -->

### While Loops

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-008.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember i as 0
while i is less than 5 do
    show i
    remember i as i + 1
end
```

</details>
<!-- mslc-svg:end -->

### Break and Continue

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-009.svg)

<details>
<summary>View/copy source</summary>

```mslc
repeat 10 times
    if true then
        break
    end
end

remember i as 0
while i is less than 10 do
    remember i as i + 1
    if i is less than 5 then
        continue
    end
    show i
end
```

</details>
<!-- mslc-svg:end -->

Using `break` or `continue` outside a loop is a runtime error.

## Variables and Types

The runtime value categories include:

| Category | Examples |
| --- | --- |
| Number | `42`, `-7`, `3.14` |
| String | `"hello"`, `"MSLC"` |
| Boolean | `true`, `false` |
| Object | An instance of a declared class |

Identifiers are names for variables and callable objects. There is no explicit variable type declaration.

Object member fields use dot or possessive syntax in expressions, for example:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-010.svg)

<details>
<summary>View/copy source</summary>

```mslc
show person.name
show person's name
```

</details>
<!-- mslc-svg:end -->

Assignment to a member uses `set`:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-011.svg)

<details>
<summary>View/copy source</summary>

```mslc
set person.name as "Ava"
set person's name as "Ava"
```

</details>
<!-- mslc-svg:end -->

## Expressions

### Arithmetic

| Syntax | Meaning |
| --- | --- |
| `a + b`, `a plus b` | Addition |
| `a - b`, `a minus b` | Subtraction |
| `a * b`, `a multiply b`, `a times b` | Multiplication |
| `a / b`, `a divide b` | Division |
| `a % b`, `a modulo b` | Modulo |
| `a ^ b` | Exponentiation |

### Comparison

| Syntax | Meaning |
| --- | --- |
| `a is b`, `a == b` | Equal |
| `a != b` | Not equal |
| `a is greater than b`, `a > b` | Greater than |
| `a >= b` | Greater than or equal |
| `a is less than b`, `a < b` | Less than |
| `a <= b` | Less than or equal |

Comparison phrases should use the complete form:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-012.svg)

<details>
<summary>View/copy source</summary>

```mslc
if temperature is greater than 30 then
    show "hot"
end
```

</details>
<!-- mslc-svg:end -->

### Logical and Unary

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-013.svg)

<details>
<summary>View/copy source</summary>

```mslc
if a is greater than 0 and not false then
    show "valid"
end

remember opposite as not true
remember negative as -10
```

</details>
<!-- mslc-svg:end -->

Use parentheses for grouping:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-014.svg)

<details>
<summary>View/copy source</summary>

```mslc
show (10 + 5) * 2
```

</details>
<!-- mslc-svg:end -->

## Functions

### Declaration

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-015.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called greet
    receive name
    show "Hello, " + name
end
```

</details>
<!-- mslc-svg:end -->

Call a function:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-016.svg)

<details>
<summary>View/copy source</summary>

```mslc
call greet with "World"
```

</details>
<!-- mslc-svg:end -->

### Parameters

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-017.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called add
    receive left, right
    return left + right
end

remember total as call add with 10, 20
show total
```

</details>
<!-- mslc-svg:end -->

Parameter lists are comma-separated.

### Return Values

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-018.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called swap
    receive left, right
    return right, left
end

remember first, second as call swap with 1, 2
show first
show second
```

</details>
<!-- mslc-svg:end -->

A return statement may return no value or a comma-separated list of values.

### Recursion

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-019.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called factorial
    receive n
    if n is less than or equal to 1 then
        return 1
    end
    return n * call factorial with n - 1
end

show call factorial with 6
```

</details>
<!-- mslc-svg:end -->

The interpreter call depth is limited to 256 frames.

## Classes and Objects

Declare a class:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-020.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Person
    constructor
        receive name
        set self's name as name
    end

    action introduce
        show "My name is " + self's name
    end
end
```

</details>
<!-- mslc-svg:end -->

Create an object:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-021.svg)

<details>
<summary>View/copy source</summary>

```mslc
create an object from Person with "Ada" called ada
tell ada to introduce
show ada's name
```

</details>
<!-- mslc-svg:end -->

### Constructors

- A constructor is declared with `constructor`.
- Constructor parameters are declared with `receive`.
- Constructor arguments follow `with` when creating an object.
- A constructor runs automatically during object creation.

If no constructor is declared, an object can still be created with:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-022.svg)

<details>
<summary>View/copy source</summary>

```mslc
create an object from Counter called counter
```

</details>
<!-- mslc-svg:end -->

### Actions

Actions belong to a class and may receive parameters or return values:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-023.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Counter
    remember value as 0

    action add
        receive amount
        set self's value as self's value plus amount
    end

    action get
        return self's value
    end
end

create an object from Counter called counter
tell counter to add with 5
remember value as tell counter to get
show value
```

</details>
<!-- mslc-svg:end -->

Normal actions receive an implicit `self` receiver.

### `@noself`

An action can opt out of the implicit receiver:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-024.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Calculator
    @noself
    action add
        receive left, right
        return left + right
    end
end

create an object from Calculator called calculator
remember result as tell calculator to add with 10, 20
show result
```

</details>
<!-- mslc-svg:end -->

## Modules and Imports

Modules are `.mslc` files loaded relative to the importing source file.

Export a function, variable, or class:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-025.svg)

<details>
<summary>View/copy source</summary>

```mslc
export create a function called greet
    receive name
    show "Hello, " + name
end

export remember version as "1.0"
```

</details>
<!-- mslc-svg:end -->

Import specific names:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-026.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Helpers import greet, version
```

</details>
<!-- mslc-svg:end -->

Aliases:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-027.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Helpers import greet as hello
call hello with "World"
```

</details>
<!-- mslc-svg:end -->

Wildcard import:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-028.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Helpers import *
```

</details>
<!-- mslc-svg:end -->

The interpreter caches loaded modules, resolves relative paths, and detects circular module imports.

### Cache Behavior

Module loading uses an on-disk cache under the module directory as `_cache.mslc` files. Cache sources are compiled and loaded to accelerate repeated module execution.

## Interactive Input

Use `ask` to read a typed value from standard input:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-029.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember name as ask "Name:"
show name
```

</details>
<!-- mslc-svg:end -->

Supported type suffixes:

| Type | Accepted names |
| --- | --- |
| String | `str`, `string` |
| Integer | `int`, `integer`, `long` |
| Character | `char` |
| Floating point | `float`, `double` |
| Boolean | `bool`, `boolean` |

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-030.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember age as ask "Age:" with int
remember ratio as ask "Ratio:" with float default 1.5
```

</details>
<!-- mslc-svg:end -->

Without `with type`, input is stored as a string.

## Built-ins

Built-ins are called with normal function-call syntax:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/interpreter-readme-031.svg)

<details>
<summary>View/copy source</summary>

```mslc
show call sqrt with 25
show call pow with 2, 8
```

</details>
<!-- mslc-svg:end -->

### Mathematics

`sqrt`, `pow`, `abs`, `round`, `floor`, `ceil`, `min`, `max`, `log10`, `ln`, `exp`, `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `degrees`, `radians`, `sign`, `isqrt`, `icbrt`.

### Number Properties

`is_even`, `is_odd`, `is_prime`, `is_perfect`, `is_perfect_square`, `is_perfect_cube`, `is_power_of_two`, `is_power_of_three`, `is_power_of_five`, `is_power_of_six`, `is_power_of_seven`, `is_power_of_eight`, `is_power_of_nine`, `is_power_of_ten`, `is_power_of`, `is_power_of_base`, `is_triangular`, `is_fibonacci`.

### Number Operations

`gcd`, `lcm`, `gcd_list`, `lcm_list`, `factorial`, `fibonacci`, `sum_of_digits`, `reverse_number`, `is_palindrome`, `count_digits`, `is_armstrong`.

Argument counts and numeric requirements are enforced at runtime. Built-ins may return numbers or booleans depending on the operation.

## Error Handling

Parser errors include source filename, line, and column information when available. Runtime errors are written to standard error and stop execution.

Common failures include:

- Unknown files or invalid `.mslc` extension
- Unterminated blocks
- Invalid syntax
- Undefined variables or functions
- Incorrect argument counts
- Invalid built-in argument types
- Division by zero
- Unhandled module resolution
- Circular module imports
- `break` or `continue` outside a loop
- Exceeding call or loop safety limits

## Tests

Run all module tests:

```bash
make test
```

The test target:

1. Builds each `compiler/tests/module*_test.c` file.
2. Writes executables to `build/`.
3. Runs each executable.
4. Reports the pass/fail count.
5. Returns failure if any test fails.

Component tests also exist for lexer and parser behavior:

```text
compiler/tests/lexer_test.c
compiler/tests/parser_test.c
compiler/tests/interpreter_test.c
```

Build or run a component test manually:

```bash
mkdir -p build
clang -std=c99 -Wall -Wextra -Wpedantic \
  -Icompiler/include \
  compiler/src/lexer.c compiler/src/ast.c compiler/src/parser.c \
  compiler/src/environment.c compiler/src/interpreter.c \
  compiler/tests/parser_test.c -lm -o build/parser_test

./build/parser_test
```

## Project Structure

```text
Interpreter/
├── compiler/
│   ├── include/
│   │   ├── ast.h
│   │   ├── environment.h
│   │   ├── interpreter.h
│   │   ├── lexer.h
│   │   └── parser.h
│   ├── src/
│   │   ├── ast.c
│   │   ├── environment.c
│   │   ├── interpreter.c
│   │   ├── lexer.c
│   │   ├── main.c
│   │   └── parser.c
│   └── tests/
├── Core/
├── assets/
├── backups/
├── build/
├── Makefile
└── readme.md
```

`backups/` and `build/` are generated or archival directories and are not sources of truth for implementation.

## Development Guide

### Add a Keyword

1. Add a token in `compiler/include/lexer.h`.
2. Update keyword recognition in `compiler/src/lexer.c`.
3. Add parser handling in `compiler/src/parser.c`.
4. Extend AST representation if needed.
5. Implement evaluation in `compiler/src/interpreter.c`.
6. Add positive and negative tests.
7. Update this documentation and VS Code grammar.

### Add a Built-in

1. Implement argument-count and type validation.
2. Evaluate the operation.
3. Return a runtime value through the existing built-in result mechanism.
4. Add unit or module tests.
5. Add hover and completion documentation to the extension.

### Add a Statement

New statement support normally touches:

- Lexer
- Parser
- AST
- Interpreter
- C regression tests
- VS Code TextMate grammar

Always verify both valid and invalid cases.

## Limitations

MSLC is an educational interpreter. Current limitations include:

- No native compilation
- No bytecode compiler or virtual machine
- No static type system
- No user-level exception mechanism
- No general-purpose array/list/dictionary API
- No inheritance or class-level constructor overloading
- Loop and call-depth safety limits
- Module cache behavior depends on source/cache implementation
- Runtime and parser behavior may evolve as tests are expanded

## License

The interpreter is distributed under the MIT License. See [`LICENSE`](LICENSE).
