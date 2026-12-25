# ML — English-Like Programming Language

# ML

### Making Programming More Readable.

**An educational programming language implemented in C99.**

![Language](https://img.shields.io/badge/Language-C99-blue)
![Platform](https://img.shields.io/badge/Platform-macOS%20%7C%20Linux-lightgrey)
![Architecture](https://img.shields.io/badge/Architecture-Tree--Walking%20Interpreter-purple)
![Source](https://img.shields.io/badge/Source-.mslc-orange)
![Tests](https://img.shields.io/badge/Testing-Module%20Based-success)

---

## 📚 Table of Contents

1. [Introduction](#-introduction)
2. [Project Overview](#-project-overview)
3. [Features](#-features)
4. [ML Code Highlighting](#-ml-code-highlighting)
5. [Architecture](#-architecture)
6. [Execution Pipeline](#-execution-pipeline)
7. [Requirements](#-requirements)
8. [Installation](#-installation)
9. [Running Programs](#-running-programs)
10. [Language Syntax](#-language-syntax)
11. [Variables and Data Types](#-variables-and-data-types)
12. [Operators](#-operators)
13. [Conditional Statements](#-conditional-statements)
14. [Loops](#-loops)
15. [Functions](#-functions)
16. [Built-in Functions](#-built-in-functions)
17. [Complete Examples](#-complete-examples)
18. [Error Handling](#-error-handling)
19. [Testing](#-testing)
20. [Project Structure](#-project-structure)
21. [Development Guide](#-development-guide)
22. [Current Limitations](#-current-limitations)
23. [Future Roadmap](#-future-roadmap)
24. [License](#-license)

---

# 🎯 Introduction

**ML** is an educational programming language implementation written in C99.

It allows programmers to write instructions using readable, English-like syntax.

Traditional programming languages often require symbols and syntax that can be difficult for beginners to understand.

ML provides a different approach.

For example, instead of writing a traditional variable declaration, ML uses:

ML EXAMPLE

![ML SOURCE example](assets/ml-code-panels/01_ml_code_035.svg)

ML is designed to help students and developers understand how programming languages work internally.

It includes a lexer, recursive-descent parser, abstract syntax tree, environment, and tree-walking interpreter.

**Important:** ML currently interprets source code directly. It is not currently a native machine-code or bytecode compiler.

---

# 🌟 Project Overview

| Property                | Details                        |
| ----------------------- | ------------------------------ |
| Project                 | ML                             |
| Language implementation | C99                            |
| Language style          | English-like                   |
| Source extension        | `.mslc`                          |
| Execution model         | Tree-walking interpreter       |
| Parser                  | Recursive descent              |
| Data types              | Numbers, strings, booleans, objects |
| Functions               | User-defined and built-in      |
| Recursion               | Supported                      |
| Loops                   | Repeat and while               |
| Testing                 | Module-based integration tests |
| Build system            | Make                           |

## Project Goals

ML aims to:

- Make programming syntax easier to read.
- Demonstrate how interpreters work.
- Provide a structured language implementation in C.
- Support variables and expressions.
- Support conditional execution and loops.
- Support reusable and recursive functions.
- Provide mathematical and number-analysis functions.
- Maintain a modular and testable codebase.

---

# ✨ Features

## Language Features

- English-like statements.
- Variables and assignments.
- Numeric expressions.
- String values.
- Boolean values.
- Arithmetic operations.
- Comparison operations.
- Logical operations.
- Conditional statements.
- Repeat loops.
- While loops.
- Break and continue.
- User-defined functions.
- Multiple function parameters.
- Multiple return values.
- Recursive functions.
- Classes, per-instance object fields, and actions (methods).
- Object member reads and updates, `this`, and method return values.
- Built-in mathematical functions.

## Interpreter Features

- Lexical analysis.
- Token generation.
- Recursive-descent parsing.
- Abstract Syntax Tree construction.
- Expression evaluation.
- Variable environments.
- Function invocation.
- Runtime error handling.
- Line and column tracking.

---

<span>ML SOURCE</span>
<span>EXAMPLE 01</span>

![ML SOURCE example](assets/ml-code-panels/01_ml_code_036.svg)

---

# 🏗️ Architecture

ML uses a modular architecture.

Each component has a specific responsibility.

## Main Components

### 1. Lexer

The lexer reads source code and converts it into tokens.

Responsibilities:

- Recognizing keywords.
- Recognizing identifiers.
- Recognizing numbers.
- Recognizing strings.
- Recognizing operators.
- Recognizing punctuation.
- Handling comments.
- Tracking source positions.

### 2. Parser

The parser receives tokens and validates their structure.

ML uses recursive-descent parsing.

Responsibilities:

- Parsing expressions.
- Parsing statements.
- Parsing conditions.
- Parsing loops.
- Parsing function declarations.
- Parsing function calls.
- Constructing AST nodes.

### 3. Abstract Syntax Tree

The AST represents the logical structure of a program.

For example:

`remember result as 10 plus 20`

Conceptual structure:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_037.svg)

### 4. Environment

The environment stores variables and their values.

Example:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_038.svg)

### 5. Interpreter

The interpreter executes AST nodes.

Responsibilities:

- Evaluating expressions.
- Reading and updating variables.
- Executing conditions.
- Executing loops.
- Managing function calls.
- Handling return values.
- Reporting runtime errors.

---

# 🔄 Execution Pipeline

The general execution process is:

![MERMAID SOURCE example](assets/ml-code-panels/01_ml_code_039.svg)

## Execution Steps

1. The user creates an `.mslc` file.
2. The lexer reads the source.
3. The lexer generates tokens.
4. The parser analyzes the tokens.
5. The parser constructs an AST.
6. The interpreter evaluates the AST.
7. The environment stores variable values.
8. The program produces output.

---

# 💻 Requirements

Required tools:

- macOS, Linux or Windows.
- Clang or GCC.
- Make.
- C99-compatible compiler.
- Standard C library.
- Standard math library.

Check the compiler:

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_040.svg)

Check Make:

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_041.svg)

---

# 📦 Installation

## 1. Obtain the Project

Clone or download the ML project repository.

## 2. Build

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_042.svg)

## 3. Install

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_043.svg)

The installation target is expected to create a command link at:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_044.svg)

Ensure this directory is included in your PATH.

## 4. Verify

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_045.svg)

Note: A version command must be implemented by the CLI for this verification command to work.

---

# ▶️ Running Programs

ML source files use the `.mslc` extension.

Create a file:

`hello.mslc`

Example:

HELLO.ML

![ML SOURCE example](assets/ml-code-panels/01_ml_code_046.svg)

Run:

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_047.svg)

Expected output:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_048.svg)

You can also run the compiled executable directly:

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_049.svg)

---

# 🧠 Language Syntax

## 1. Comments

ML supports `#` comments.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_001.svg)

## 2. Output

Use `show` to display a value.

![ML SOURCE example](assets/ml-code-panels/01_ml_code_050.svg)

## 3. Variables

Use `remember` to declare or update a variable.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_002.svg)

## 4. Variable Updates

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_003.svg)

## 5. Multiple Assignments

ML supports multiple return values from functions.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_004.svg)

---

# 🔢 Variables and Data Types

ML currently supports numbers, strings, booleans, and object instances.

## Numbers

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_005.svg)

## Strings

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_006.svg)

## Booleans

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_007.svg)

### Data Type Reference

| Type    | Example   |
| ------- | --------- |
| Integer | `18`      |
| Decimal | `99.50`   |
| String  | `"Hello"` |
| Object  | `counter` |
| Boolean | `true`    |
| Boolean | `false`   |

---

# ➗ Operators

## Arithmetic Operators

| Operator   | Meaning        |
| ---------- | -------------- |
| `+`        | Addition       |
| `plus`     | Addition       |
| `-`        | Subtraction    |
| `minus`    | Subtraction    |
| `*`        | Multiplication |
| `multiply` | Multiplication |
| `times`    | Multiplication |
| `/`        | Division       |
| `divide`   | Division       |
| `%`        | Modulo         |
| `modulo`   | Modulo         |
| `^`        | Power          |

Example:

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_008.svg)

## Comparison Operators

| Operator       | Meaning      |
| -------------- | ------------ |
| `is`           | Equal        |
| `==`           | Equal        |
| `!=`           | Not equal    |
| `greater than` | Greater than |
| `less than`    | Less than    |
| `>`            | Greater than |
| `<`            | Less than    |

Example:

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_009.svg)

## Logical Operators

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_010.svg)

Supported operators:

- `and`
- `or`
- `not`

---

# 🔀 Conditional Statements

Use `if` to execute instructions based on a condition.

## Basic If

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_011.svg)

## If and Otherwise

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_012.svg)

## Logical Conditions

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_013.svg)

---

# 🔁 Loops

ML supports repeat and while loops.

## Repeat Loop

A repeat loop executes a block a fixed number of times.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_014.svg)

## Repeat with Variables

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_015.svg)

## While Loop

A while loop executes while its condition remains true.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_016.svg)

Expected output:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_051.svg)

## Break

`break` exits the current loop.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_017.svg)

## Continue

`continue` skips the remaining statements in the current iteration.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_018.svg)

**Loop protection:** ML has a loop execution limit of 1,000,000 iterations.

---

# 🧩 Functions

Functions provide reusable program logic.

ML supports user-defined functions, parameters, return values, and recursion.

## 1. Function Declaration

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_019.svg)

## 2. Functions with Parameters

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_020.svg)

Expected output:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_052.svg)

## 3. Multiple Parameters

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_021.svg)

## 4. Conditional Functions

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_022.svg)

## 5. Recursive Functions

A recursive function calls itself.

Example: Factorial.

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_023.svg)

Expected output:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_053.svg)

## 6. Multiple Return Values

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_024.svg)

Expected output:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_054.svg)

---

# 🧱 Classes and Objects

Classes define fields and actions (methods). Each created object receives its
own copy of the class fields. Use `this.member` inside an action to read the
current object's field, `set object.member to value` to update a field, and
`tell object to action` to invoke a method. Actions may receive parameters and
return values.

```ml
create a class called Counter
    remember value as 0

    action add
        receive amount
        set this.value to this.value plus amount
    end

    action currentValue
        return this.value
    end
end

create an object from Counter called first
create an object from Counter called second

tell first to add with 5
tell second to add with 2
show first.value
show second.value
remember current as tell first to currentValue
show current
```

The output is `5`, `2`, and `5`, demonstrating independent fields and a method
return value. Classes must be declared before their instances are created.
Class bodies currently support field declarations and actions; inheritance
and constructors are not implemented.

---

# 📚 Built-in Functions

ML provides built-in mathematical and number-analysis functionality.

Examples:

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_025.svg)

## Mathematical Functions

| Function | Purpose                |
| -------- | ---------------------- |
| `sqrt`   | Square root            |
| `pow`    | Power                  |
| `abs`    | Absolute value         |
| `floor`  | Round downward         |
| `ceil`   | Round upward           |
| `round`  | Round a number         |
| `trunc`  | Remove fractional part |
| `sin`    | Sine                   |
| `cos`    | Cosine                 |
| `tan`    | Tangent                |
| `asin`   | Inverse sine           |
| `acos`   | Inverse cosine         |
| `atan`   | Inverse tangent        |
| `ln`     | Natural logarithm      |
| `log`    | Logarithm              |
| `exp`    | Exponential            |

## Number Operations

| Function        | Purpose                  |
| --------------- | ------------------------ |
| `gcd`           | Greatest common divisor  |
| `gcd_list`      | GCD of multiple integers |
| `lcm`           | Least common multiple    |
| `lcm_list`      | LCM of multiple integers |
| `reverse`       | Reverse a number         |
| `is_palindrome` | Check numeric palindrome |

## Other Number Analysis

The documented built-in collection also includes operations for:

- Counting digits.
- Summing digits.
- Reversing numbers.
- Factorial calculations.
- Fibonacci calculations.
- Prime-number checks.
- Even and odd checks.
- Perfect-number checks.
- Perfect-square checks.
- Perfect-cube checks.
- Triangular-number checks.
- Fibonacci-number checks.
- Power-of-base checks.

Exact built-in names and argument requirements should be checked against the current interpreter implementation.

---

# 💻 Complete Examples

## Example 1 — Calculator

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_026.svg)

## Example 2 — Number Checker

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_027.svg)

## Example 3 — Banking Transaction

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_028.svg)

## Example 4 — Fibonacci Sequence

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_029.svg)

## Example 5 — Factorial

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_030.svg)

---

# ⚠️ Error Handling

ML reports errors during parsing and program execution.

## Parser Errors

Parser errors occur when the source does not follow the expected grammar.

Incorrect:

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_031.svg)

Correct:

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_032.svg)

## Missing End

Incorrect:

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_033.svg)

Correct:

![ML syntax-highlighted code example](assets/ml-code-panels/01_ml_code_034.svg)

## Runtime Errors

Runtime errors may occur because of:

- Invalid function arguments.
- Incorrect argument counts.
- Unknown functions.
- Invalid mathematical operations.
- Unsupported values.

---

# 🧪 Testing

ML includes module-based integration tests.

Test sources are located in:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_055.svg)

The project has a collection of module test files, including:

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_056.svg)

## Run Tests

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_057.svg)

## Build

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_058.svg)

## Clean

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_059.svg)

## Build Using GCC

![BASH SOURCE example](assets/ml-code-panels/01_ml_code_060.svg)

A test passes when its compilation and execution complete successfully and its expected behavior is verified.

---

# 🗂️ Project Structure

![TEXT SOURCE example](assets/ml-code-panels/01_ml_code_061.svg)

## Directory Responsibilities

| Directory           | Responsibility       |
| ------------------- | -------------------- |
| `compiler/include/` | Header files         |
| `compiler/src/`     | Implementation files |
| `compiler/tests/`   | Test programs        |
| `examples/`         | Example ML programs  |
| `backups/`          | Backup files         |
| `build/`            | Compiled outputs     |

---

# 🛠️ Development Guide

ML uses a modular implementation.

Adding new language functionality may require changes to several components.

## Adding a Keyword

Typical steps:

1. Add a token definition.
2. Register the keyword in the lexer.
3. Add parser support.
4. Add AST representation if necessary.
5. Add interpreter behavior.
6. Create tests.

## Adding a Built-in Function

Typical steps:

1. Identify the function name.
2. Validate argument count.
3. Validate argument types.
4. Perform the operation.
5. Return the correct runtime value.
6. Add positive and negative tests.

## Adding a New Statement

A new statement may require modifications to:

- Lexer.
- Parser.
- AST.
- Interpreter.
- Regression tests.

Always run the test suite after modifying core functionality.

---

# ⚠️ Current Limitations

ML is an educational interpreter.

Current limitations include:

- No native machine-code generation.
- No bytecode generation.
- No virtual machine.
- Limited built-in value categories.
- Source files use `.mslc`.
- Statements are newline-delimited.
- Blocks use `end`.
- Loops have an iteration limit.
- Built-in functions have argument requirements.

---

# 🛣️ Future Roadmap

Possible future improvements:

## Language Development

- Arrays.
- Lists.
- Dictionaries.
- Modules and imports.
- File handling.
- User input.
- Exception handling.
- Advanced string operations.

## Compiler Development

- Bytecode generation.
- Virtual machine.
- Intermediate representation.
- Optimization passes.
- Static type checking.
- Symbol tables.
- Native-code generation.

## Developer Experience

- Improved VS Code extension.
- Custom syntax highlighting.
- Diagnostics.
- Debugging support.
- Interactive REPL.
- Documentation generator.
- Package manager.

These are proposed improvements, not currently implemented features.

---

# 📄 License

ML is distributed under the MIT License.

See the `LICENSE` file for complete terms.

---

# ML

**Built with C. Designed for Learning.**

_Making Programming More Readable._
