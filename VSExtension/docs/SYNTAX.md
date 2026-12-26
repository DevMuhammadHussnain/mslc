# MSLC Syntax Reference

The official syntax reference for **MSLC (My Language, Simple Code)**.

This document describes syntax accepted by the MSLC compiler parser and lexer. It is intended for language users, contributors, and developers building MSLC tooling.

> **Source of truth:** The compiler implementation defines the actual language grammar and runtime behavior. Editor highlighting and completion are tooling features, not substitutes for compiler validation.

## Table of Contents

- [1. Program Structure](#1-program-structure)
- [2. Comments and Statements](#2-comments-and-statements)
- [3. Variables](#3-variables)
- [4. Output](#4-output)
- [5. Expressions and Operators](#5-expressions-and-operators)
- [6. Conditions](#6-conditions)
- [7. Loops](#7-loops)
- [8. Functions](#8-functions)
- [9. Classes and Objects](#9-classes-and-objects)
- [10. Imports and Exports](#10-imports-and-exports)
- [11. Member Access and Assignment](#11-member-access-and-assignment)
- [12. Return, Break, and Continue](#12-return-break-and-continue)
- [13. Language Keywords](#13-language-keywords)
- [14. Syntax Quick Reference](#14-syntax-quick-reference)

---

## 1. Program Structure

An MSLC program consists of statements arranged in blocks.

Statements are separated by newlines. Block-based constructs use `end` to mark their closing boundary.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-001.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember message as "Hello, MSLC"
show message
```

</details>
<!-- mslc-svg:end -->

A block commonly follows this structure:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-002.svg)

<details>
<summary>View/copy source</summary>

```mslc
some construct
    statement
    statement
end
```

</details>
<!-- mslc-svg:end -->

Indentation improves readability. The parser uses newlines and block terminators to identify statement boundaries.

## 2. Comments and Statements

Use `#` for comments:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-003.svg)

<details>
<summary>View/copy source</summary>

```mslc
# This is a comment
show "Hello"
```

</details>
<!-- mslc-svg:end -->

Keep statements on separate lines for clear parsing:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-004.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember name as "Hussnain"
show name
```

</details>
<!-- mslc-svg:end -->

## 3. Variables

Declare a variable with `remember` and initialize it using `as`.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-005.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember name as "Hussnain"
remember age as 20
remember active as true
```

</details>
<!-- mslc-svg:end -->

### Multiple variable names

The parser accepts comma-separated names:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-006.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember first, second as "Hello"
```

</details>
<!-- mslc-svg:end -->

### Using variables

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-007.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember language as "MSLC"
show language
```

</details>
<!-- mslc-svg:end -->

Variable declarations require an initializer expression after `as`.

## 4. Output

Use `show` to evaluate and display an expression.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-008.svg)

<details>
<summary>View/copy source</summary>

```mslc
show "Hello, World!"
show 100
show true
```

</details>
<!-- mslc-svg:end -->

Expressions can also be displayed:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-009.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember first as 10
remember second as 20

show first + second
```

</details>
<!-- mslc-svg:end -->

## 5. Expressions and Operators

MSLC expressions support arithmetic, comparisons, logical operations, literals, identifiers, and member access.

### Arithmetic operators

| Operator          | Meaning        |
| ----------------- | -------------- |
| `+` or `plus`     | Addition       |
| `-` or `minus`    | Subtraction    |
| `*` or `multiply` | Multiplication |
| `/` or `divide`   | Division       |
| `%` or `modulo`   | Modulo         |
| `^`               | Exponentiation |

Examples:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-010.svg)

<details>
<summary>View/copy source</summary>

```mslc
show 10 + 5
show 10 - 5
show 10 * 5
show 10 / 5
show 10 % 3
show 2 ^ 3
```

</details>
<!-- mslc-svg:end -->

### Comparison operators

| Syntax                | Meaning               |
| --------------------- | --------------------- |
| `is` or `==`          | Equality              |
| `!=`                  | Inequality            |
| `greater than` or `>` | Greater than          |
| `less than` or `<`    | Less than             |
| `>=`                  | Greater than or equal |
| `<=`                  | Less than or equal    |

Examples:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-011.svg)

<details>
<summary>View/copy source</summary>

```mslc
show 10 is 10
show 10 == 10
show 10 != 5
show 10 greater than 5
show 5 less than 10
show 10 >= 10
show 5 <= 10
```

</details>
<!-- mslc-svg:end -->

The word-based comparison forms `greater than` and `less than` require the word `than`.

### Logical operators

| Operator | Meaning     |
| -------- | ----------- |
| `and`    | Logical AND |
| `or`     | Logical OR  |
| `not`    | Logical NOT |

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-012.svg)

<details>
<summary>View/copy source</summary>

```mslc
show true and false
show true or false
show not false
```

</details>
<!-- mslc-svg:end -->

### Operator precedence

The parser evaluates expression structure according to these precedence levels, from highest to lowest:

| Priority | Operators             |
| -------- | --------------------- |
| 1        | Member access         |
| 2        | Unary `+`, `-`, `not` |
| 3        | `^`                   |
| 4        | `*`, `/`, `%`         |
| 5        | `+`, `-`              |
| 6        | Comparisons           |
| 7        | `and`                 |
| 8        | `or`                  |

Exponentiation is right-associative. The other binary operator levels are parsed left-associatively.

Use parentheses where supported by the expression grammar to make complex expressions easier to understand.

### Boolean values

The lexer recognizes:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-013.svg)

<details>
<summary>View/copy source</summary>

```mslc
true
false
```

</details>
<!-- mslc-svg:end -->

Use these values in conditions and logical expressions.

## 6. Conditions

Use `if`, `then`, and `end` to create a conditional block.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-014.svg)

<details>
<summary>View/copy source</summary>

```mslc
if true then
    show "Condition is true"
end
```

</details>
<!-- mslc-svg:end -->

### Otherwise branch

Use `otherwise` for the alternative branch.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-015.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember age as 20

if age greater than 17 then
    show "Adult"
otherwise
    show "Under 18"
end
```

</details>
<!-- mslc-svg:end -->

The parser requires a new line after `then` and after `otherwise`.

### Logical conditions

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-016.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember age as 20
remember active as true

if age greater than 17 and active then
    show "Access granted"
otherwise
    show "Access denied"
end
```

</details>
<!-- mslc-svg:end -->

Conditions are evaluated as expressions. The runtime determines whether the resulting value is a valid boolean condition.

## 7. Loops

### Repeat loop

Use `repeat` followed by a count and `times`.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-017.svg)

<details>
<summary>View/copy source</summary>

```mslc
repeat 3 times
    show "Repeated"
end
```

</details>
<!-- mslc-svg:end -->

The count is an expression. The parser requires `times` followed by a newline.

### While loop

Use `while` followed by a condition and `do`.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-018.svg)

<details>
<summary>View/copy source</summary>

```mslc
while true do
    show "Running"
    break
end
```

</details>
<!-- mslc-svg:end -->

The parser requires a newline after `do`.

### Loop control

Use `break` to exit a loop and `continue` to proceed to the next iteration.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-019.svg)

<details>
<summary>View/copy source</summary>

```mslc
repeat 5 times
    show "Iteration"
    break
end
```

</details>
<!-- mslc-svg:end -->

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-020.svg)

<details>
<summary>View/copy source</summary>

```mslc
repeat 5 times
    continue
    show "This statement may be skipped"
end
```

</details>
<!-- mslc-svg:end -->

These statements are parsed independently of the loop construct. Their valid runtime use depends on being executed within a loop.

## 8. Functions

### Function declaration

Create a function with `create a function called`.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-021.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called greet
    show "Hello!"
end
```

</details>
<!-- mslc-svg:end -->

### Functions with parameters

Use `receive` to declare parameters.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-022.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called greet
receive name
    show name
end
```

</details>
<!-- mslc-svg:end -->

Multiple parameters are comma-separated:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-023.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called introduce
receive name, age
    show name
    show age
end
```

</details>
<!-- mslc-svg:end -->

### Calling functions

Use `call` followed by the function name.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-024.svg)

<details>
<summary>View/copy source</summary>

```mslc
call greet
```

</details>
<!-- mslc-svg:end -->

Pass arguments with `with`:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-025.svg)

<details>
<summary>View/copy source</summary>

```mslc
call greet with "Hussnain"
```

</details>
<!-- mslc-svg:end -->

Multiple arguments are comma-separated:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-026.svg)

<details>
<summary>View/copy source</summary>

```mslc
call introduce with "Hussnain", 20
```

</details>
<!-- mslc-svg:end -->

### Returning values

Use `return` to return from a function.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-027.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called get_message
    return "Hello from MSLC"
end
```

</details>
<!-- mslc-svg:end -->

A return statement can also appear without a value:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-028.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called stop
    return
end
```

</details>
<!-- mslc-svg:end -->

## 9. Classes and Objects

### Class declaration

Create a class with `create a class called`.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-029.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Person
end
```

</details>
<!-- mslc-svg:end -->

### Constructor

Declare a constructor inside the class.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-030.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Person
    constructor
        receive name
        show name
    end
end
```

</details>
<!-- mslc-svg:end -->

### Actions

Actions define methods inside a class.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-031.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Person
    action introduce
        show "Hello!"
    end
end
```

</details>
<!-- mslc-svg:end -->

Actions can receive parameters:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-032.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Person
    action greet
        receive name
        show name
    end
end
```

</details>
<!-- mslc-svg:end -->

### Creating objects

Use `create an object from` followed by the class name and `called`.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-033.svg)

<details>
<summary>View/copy source</summary>

```mslc
create an object from Person called user
```

</details>
<!-- mslc-svg:end -->

Constructor arguments can be passed with `with`:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-034.svg)

<details>
<summary>View/copy source</summary>

```mslc
create an object from Person with "Hussnain" called user
```

</details>
<!-- mslc-svg:end -->

### Calling actions

Use `tell` followed by the object, `to`, and the action name.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-035.svg)

<details>
<summary>View/copy source</summary>

```mslc
tell user to introduce
```

</details>
<!-- mslc-svg:end -->

Pass action arguments with `with`:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-036.svg)

<details>
<summary>View/copy source</summary>

```mslc
tell user to greet with "Hussnain"
```

</details>
<!-- mslc-svg:end -->

### Actions without automatic self handling

The parser supports `@noself` immediately before an action declaration.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-037.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Utility
    @noself
    action help
        show "Utility action"
    end
end
```

</details>
<!-- mslc-svg:end -->

The `@noself` directive must be on its own line and must precede an action.

## 10. Imports and Exports

### Importing names

Use `from` and `import` to import declarations from a module.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-038.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Hello import function_name
```

</details>
<!-- mslc-svg:end -->

Multiple names can be imported:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-039.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Hello import function_name, var
```

</details>
<!-- mslc-svg:end -->

### Import aliases

Use `as` to assign an imported name an alias.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-040.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Hello import function_name as greet
```

</details>
<!-- mslc-svg:end -->

### Importing all names

The parser accepts `*` as an imported item.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-041.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Hello import *
```

</details>
<!-- mslc-svg:end -->

### Qualified module paths

Module paths can contain dot-separated identifiers.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-042.svg)

<details>
<summary>View/copy source</summary>

```mslc
from package.module import greet
```

</details>
<!-- mslc-svg:end -->

### Exporting declarations

Use `export` before a function, variable, or class declaration.

Export a function:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-043.svg)

<details>
<summary>View/copy source</summary>

```mslc
export create a function called greet
    show "Hello"
end
```

</details>
<!-- mslc-svg:end -->

Export a variable:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-044.svg)

<details>
<summary>View/copy source</summary>

```mslc
export remember message as "Hello"
```

</details>
<!-- mslc-svg:end -->

Export a class:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-045.svg)

<details>
<summary>View/copy source</summary>

```mslc
export create a class called Person
end
```

</details>
<!-- mslc-svg:end -->

The parser restricts `export` to function, variable, and class declarations.

## 11. Member Access and Assignment

### Accessing members

Use dot notation or possessive notation to access object members.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-046.svg)

<details>
<summary>View/copy source</summary>

```mslc
show person.name
show person's name
```

</details>
<!-- mslc-svg:end -->

### Assigning members

Use `set`, followed by a member expression, then `as` and the new value.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-047.svg)

<details>
<summary>View/copy source</summary>

```mslc
set person.name as "Hussnain"
```

</details>
<!-- mslc-svg:end -->

Inside a class action, `self` can be used as the object reference:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-048.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Person
    action update
        set self.name as "Hussnain"
    end
end
```

</details>
<!-- mslc-svg:end -->

The assignment target must be an object member expression.

## 12. Return, Break, and Continue

| Statement  | Purpose                               |
| ---------- | ------------------------------------- |
| `return`   | Exit a function or return a value     |
| `break`    | Exit a loop                           |
| `continue` | Continue with the next loop iteration |

Examples:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-049.svg)

<details>
<summary>View/copy source</summary>

```mslc
return
```

</details>
<!-- mslc-svg:end -->

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-050.svg)

<details>
<summary>View/copy source</summary>

```mslc
return "Finished"
```

</details>
<!-- mslc-svg:end -->

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-051.svg)

<details>
<summary>View/copy source</summary>

```mslc
break
```

</details>
<!-- mslc-svg:end -->

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-syntax-052.svg)

<details>
<summary>View/copy source</summary>

```mslc
continue
```

</details>
<!-- mslc-svg:end -->

The parser accepts `return` with no value or with one or more comma-separated expressions.

## 13. Language Keywords

The lexer recognizes the following language keywords:

| Category               | Keywords                                          |
| ---------------------- | ------------------------------------------------- |
| Variables              | `remember`, `as`                                  |
| Output                 | `show`                                            |
| Conditions             | `if`, `then`, `otherwise`, `is`                   |
| Comparisons            | `greater`, `less`, `than`                         |
| Loops                  | `repeat`, `times`, `while`, `do`                  |
| Loop control           | `break`, `continue`                               |
| Functions              | `function`, `called`, `receive`, `call`, `return` |
| Function arguments     | `with`, `joined`                                  |
| Classes                | `class`, `constructor`, `action`, `object`        |
| Object operations      | `create`, `from`, `set`, `to`, `tell`             |
| Imports and exports    | `import`, `export`                                |
| Logical operators      | `and`, `or`, `not`                                |
| Arithmetic words       | `plus`, `minus`, `multiply`, `divide`, `modulo`   |
| Boolean values         | `true`, `false`                                   |
| Other recognized words | `a`, `an`, `ask`                                  |

A recognized keyword does not necessarily mean that every possible use of that word is implemented as a standalone statement. Its accepted syntax depends on the parser.

## 14. Syntax Quick Reference

| Feature           | General form                                 |
| ----------------- | -------------------------------------------- |
| Variable          | `remember name as expression`                |
| Output            | `show expression`                            |
| Condition         | `if condition then ... end`                  |
| Alternative       | `otherwise`                                  |
| Repeat            | `repeat count times ... end`                 |
| While             | `while condition do ... end`                 |
| Function          | `create a function called name`              |
| Parameters        | `receive first, second`                      |
| Function call     | `call name with arguments`                   |
| Return            | `return expression`                          |
| Class             | `create a class called Name`                 |
| Constructor       | `constructor`                                |
| Action            | `action name`                                |
| Object            | `create an object from Name called instance` |
| Method call       | `tell instance to action`                    |
| Member assignment | `set instance.member as value`               |
| Import            | `from module import name`                    |
| Export            | `export declaration`                         |
| Loop exit         | `break`                                      |
| Next iteration    | `continue`                                   |

---

## Related Documentation

- [README](../README.md) — Project overview and getting started.
- [Features](FEATURES.md) — VS Code extension capabilities.
- [Snippets](SNIPPETS.md) — Available editor snippets.
- [Contributing](../CONTRIBUTING.md) — Contribution guidelines.

---

**MSLC** — My Language, Simple Code.
