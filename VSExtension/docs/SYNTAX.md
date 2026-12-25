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

```mslc
remember message as "Hello, MSLC"
show message
```

A block commonly follows this structure:

```mslc
some construct
    statement
    statement
end
```

Indentation improves readability. The parser uses newlines and block terminators to identify statement boundaries.

## 2. Comments and Statements

Use `#` for comments:

```mslc
# This is a comment
show "Hello"
```

Keep statements on separate lines for clear parsing:

```mslc
remember name as "Hussnain"
show name
```

## 3. Variables

Declare a variable with `remember` and initialize it using `as`.

```mslc
remember name as "Hussnain"
remember age as 20
remember active as true
```

### Multiple variable names

The parser accepts comma-separated names:

```mslc
remember first, second as "Hello"
```

### Using variables

```mslc
remember language as "MSLC"
show language
```

Variable declarations require an initializer expression after `as`.

## 4. Output

Use `show` to evaluate and display an expression.

```mslc
show "Hello, World!"
show 100
show true
```

Expressions can also be displayed:

```mslc
remember first as 10
remember second as 20

show first + second
```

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

```mslc
show 10 + 5
show 10 - 5
show 10 * 5
show 10 / 5
show 10 % 3
show 2 ^ 3
```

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

```mslc
show 10 is 10
show 10 == 10
show 10 != 5
show 10 greater than 5
show 5 less than 10
show 10 >= 10
show 5 <= 10
```

The word-based comparison forms `greater than` and `less than` require the word `than`.

### Logical operators

| Operator | Meaning     |
| -------- | ----------- |
| `and`    | Logical AND |
| `or`     | Logical OR  |
| `not`    | Logical NOT |

```mslc
show true and false
show true or false
show not false
```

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

```mslc
true
false
```

Use these values in conditions and logical expressions.

## 6. Conditions

Use `if`, `then`, and `end` to create a conditional block.

```mslc
if true then
    show "Condition is true"
end
```

### Otherwise branch

Use `otherwise` for the alternative branch.

```mslc
remember age as 20

if age greater than 17 then
    show "Adult"
otherwise
    show "Under 18"
end
```

The parser requires a new line after `then` and after `otherwise`.

### Logical conditions

```mslc
remember age as 20
remember active as true

if age greater than 17 and active then
    show "Access granted"
otherwise
    show "Access denied"
end
```

Conditions are evaluated as expressions. The runtime determines whether the resulting value is a valid boolean condition.

## 7. Loops

### Repeat loop

Use `repeat` followed by a count and `times`.

```mslc
repeat 3 times
    show "Repeated"
end
```

The count is an expression. The parser requires `times` followed by a newline.

### While loop

Use `while` followed by a condition and `do`.

```mslc
while true do
    show "Running"
    break
end
```

The parser requires a newline after `do`.

### Loop control

Use `break` to exit a loop and `continue` to proceed to the next iteration.

```mslc
repeat 5 times
    show "Iteration"
    break
end
```

```mslc
repeat 5 times
    continue
    show "This statement may be skipped"
end
```

These statements are parsed independently of the loop construct. Their valid runtime use depends on being executed within a loop.

## 8. Functions

### Function declaration

Create a function with `create a function called`.

```mslc
create a function called greet
    show "Hello!"
end
```

### Functions with parameters

Use `receive` to declare parameters.

```mslc
create a function called greet
receive name
    show name
end
```

Multiple parameters are comma-separated:

```mslc
create a function called introduce
receive name, age
    show name
    show age
end
```

### Calling functions

Use `call` followed by the function name.

```mslc
call greet
```

Pass arguments with `with`:

```mslc
call greet with "Hussnain"
```

Multiple arguments are comma-separated:

```mslc
call introduce with "Hussnain", 20
```

### Returning values

Use `return` to return from a function.

```mslc
create a function called get_message
    return "Hello from MSLC"
end
```

A return statement can also appear without a value:

```mslc
create a function called stop
    return
end
```

## 9. Classes and Objects

### Class declaration

Create a class with `create a class called`.

```mslc
create a class called Person
end
```

### Constructor

Declare a constructor inside the class.

```mslc
create a class called Person
    constructor
        receive name
        show name
    end
end
```

### Actions

Actions define methods inside a class.

```mslc
create a class called Person
    action introduce
        show "Hello!"
    end
end
```

Actions can receive parameters:

```mslc
create a class called Person
    action greet
        receive name
        show name
    end
end
```

### Creating objects

Use `create an object from` followed by the class name and `called`.

```mslc
create an object from Person called user
```

Constructor arguments can be passed with `with`:

```mslc
create an object from Person with "Hussnain" called user
```

### Calling actions

Use `tell` followed by the object, `to`, and the action name.

```mslc
tell user to introduce
```

Pass action arguments with `with`:

```mslc
tell user to greet with "Hussnain"
```

### Actions without automatic self handling

The parser supports `@noself` immediately before an action declaration.

```mslc
create a class called Utility
    @noself
    action help
        show "Utility action"
    end
end
```

The `@noself` directive must be on its own line and must precede an action.

## 10. Imports and Exports

### Importing names

Use `from` and `import` to import declarations from a module.

```mslc
from Hello import function_name
```

Multiple names can be imported:

```mslc
from Hello import function_name, var
```

### Import aliases

Use `as` to assign an imported name an alias.

```mslc
from Hello import function_name as greet
```

### Importing all names

The parser accepts `*` as an imported item.

```mslc
from Hello import *
```

### Qualified module paths

Module paths can contain dot-separated identifiers.

```mslc
from package.module import greet
```

### Exporting declarations

Use `export` before a function, variable, or class declaration.

Export a function:

```mslc
export create a function called greet
    show "Hello"
end
```

Export a variable:

```mslc
export remember message as "Hello"
```

Export a class:

```mslc
export create a class called Person
end
```

The parser restricts `export` to function, variable, and class declarations.

## 11. Member Access and Assignment

### Accessing members

Use dot notation or possessive notation to access object members.

```mslc
show person.name
show person's name
```

### Assigning members

Use `set`, followed by a member expression, then `as` and the new value.

```mslc
set person.name as "Hussnain"
```

Inside a class action, `self` can be used as the object reference:

```mslc
create a class called Person
    action update
        set self.name as "Hussnain"
    end
end
```

The assignment target must be an object member expression.

## 12. Return, Break, and Continue

| Statement  | Purpose                               |
| ---------- | ------------------------------------- |
| `return`   | Exit a function or return a value     |
| `break`    | Exit a loop                           |
| `continue` | Continue with the next loop iteration |

Examples:

```mslc
return
```

```mslc
return "Finished"
```

```mslc
break
```

```mslc
continue
```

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
