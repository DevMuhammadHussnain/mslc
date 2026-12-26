# MSLC Snippets Reference

A complete reference to the code snippets provided by the **MSLC Language Support** VS Code extension.

Snippets generate commonly used MSLC structures and statements. They help you write code faster while keeping its syntax consistent.

## Contents

- [Getting Started](#getting-started)
- [Snippet Catalog](#snippet-catalog)
- [Declarations](#declarations)
- [Classes and Objects](#classes-and-objects)
- [Functions and Calls](#functions-and-calls)
- [Variables and Output](#variables-and-output)
- [Control Flow](#control-flow)
- [Working with Placeholders](#working-with-placeholders)
- [Configuration](#configuration)
- [Snippet Availability](#snippet-availability)

## Getting Started

1. Open a file with the `.mslc` extension.
2. Place the cursor where you want to insert code.
3. Type a snippet prefix.
4. Select the matching snippet from IntelliSense.
5. Press `Enter` or `Tab` to insert it.
6. Use `Tab` to move between editable placeholders.
7. Press `Tab` after the final placeholder to finish.

Snippet suggestions are configured to appear near the top of the completion list.

## Snippet Catalog

The following 16 snippets are registered for the `mslc` language.

| Prefix        | Snippet             | Description                                     |
| ------------- | ------------------- | ----------------------------------------------- |
| `class`       | Class               | Creates a class with a constructor and action.  |
| `constructor` | Constructor         | Creates a constructor block.                    |
| `action`      | Action              | Creates a class action.                         |
| `noself`      | Action Without Self | Creates an action with the `@noself` directive. |
| `function`    | Function            | Creates a function declaration.                 |
| `receive`     | Receive Parameters  | Inserts a parameter declaration.                |
| `show`        | Show                | Inserts an output statement.                    |
| `object`      | Create Object       | Creates an object from a class.                 |
| `tell`        | Tell Object         | Calls an object's action.                       |
| `call`        | Call Function       | Calls a function.                               |
| `import`      | Import              | Imports a symbol from a module.                 |
| `export`      | Export Function     | Creates an exported function.                   |
| `remember`    | Remember Variable   | Declares a variable.                            |
| `set`         | Set Object Property | Assigns an object property.                     |
| `repeat`      | Repeat Loop         | Creates a count-based loop.                     |
| `while`       | While Loop          | Creates a condition-based loop.                 |

## Declarations

### `remember` — Variable Declaration

Creates a variable using the MSLC `remember` statement.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-001.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember variable_name as value
```

</details>
<!-- mslc-svg:end -->

### `show` — Output Statement

Inserts a statement that displays an expression.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-002.svg)

<details>
<summary>View/copy source</summary>

```mslc
show value
```

</details>
<!-- mslc-svg:end -->

### `receive` — Parameters

Inserts a parameter declaration with two editable parameter names.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-003.svg)

<details>
<summary>View/copy source</summary>

```mslc
receive first, second
```

</details>
<!-- mslc-svg:end -->

Use this inside a function, constructor, or action declaration.

## Classes and Objects

### `class` — Class Template

Creates a complete class containing a constructor and an action.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-004.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called ClassName
    constructor
        receive name
        set self's name as name
    end

    action Show_info
        show self's name
    end
end
```

</details>
<!-- mslc-svg:end -->

The generated template uses the constructor parameter as an instance property and displays it through the action.

### `constructor` — Constructor Template

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-005.svg)

<details>
<summary>View/copy source</summary>

```mslc
constructor
    receive parameters
    ...
end
```

</details>
<!-- mslc-svg:end -->

Use this inside a class to define its constructor.

### `action` — Action Template

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-006.svg)

<details>
<summary>View/copy source</summary>

```mslc
action ActionName
    receive parameters
    ...
end
```

</details>
<!-- mslc-svg:end -->

Creates an action declaration with an editable name and parameter list.

### `noself` — Action Without Implicit Self

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-007.svg)

<details>
<summary>View/copy source</summary>

```mslc
@noself
action ActionName
    receive parameters
    ...
end
```

</details>
<!-- mslc-svg:end -->

Inserts the `@noself` directive before an action declaration.

### `object` — Object Creation

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-008.svg)

<details>
<summary>View/copy source</summary>

```mslc
create an object from ClassName with arguments called objectName
```

</details>
<!-- mslc-svg:end -->

Creates an object from an existing class.

### `tell` — Object Action Call

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-009.svg)

<details>
<summary>View/copy source</summary>

```mslc
tell objectName to ActionName with arguments
```

</details>
<!-- mslc-svg:end -->

Calls an action on an object.

## Functions and Calls

### `function` — Function Declaration

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-010.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called function_name
    receive parameters
    ...
end
```

</details>
<!-- mslc-svg:end -->

Creates a function with editable name and parameter placeholders.

### `call` — Function Call

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-011.svg)

<details>
<summary>View/copy source</summary>

```mslc
call function_name with arguments
```

</details>
<!-- mslc-svg:end -->

Inserts a function call.

### `export` — Exported Function

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-012.svg)

<details>
<summary>View/copy source</summary>

```mslc
export create a function called function_name
    receive parameters
    ...
end
```

</details>
<!-- mslc-svg:end -->

Creates an exported function declaration.

### `import` — Import Symbols

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-013.svg)

<details>
<summary>View/copy source</summary>

```mslc
from module import function_name
```

</details>
<!-- mslc-svg:end -->

Inserts an import statement. Replace the module and symbol placeholders with the names you need.

## Variables and Output

For quick reference:

| Prefix     | Generated statement               |
| ---------- | --------------------------------- |
| `remember` | `remember variable_name as value` |
| `show`     | `show value`                      |
| `set`      | `set self's property as value`    |

### `set` — Object Property Assignment

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-014.svg)

<details>
<summary>View/copy source</summary>

```mslc
set self's property as value
```

</details>
<!-- mslc-svg:end -->

Creates an assignment to a property of `self`.

## Control Flow

### `repeat` — Count-Based Loop

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-015.svg)

<details>
<summary>View/copy source</summary>

```mslc
repeat 5 times
    ...
end
```

</details>
<!-- mslc-svg:end -->

Repeats a block a specified number of times. The default count is `5`.

### `while` — Condition-Based Loop

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-snippets-016.svg)

<details>
<summary>View/copy source</summary>

```mslc
while true do
    ...
end
```

</details>
<!-- mslc-svg:end -->

Repeats a block while its condition remains true.

## Working with Placeholders

Snippets use VS Code tab stops and placeholders.

| Syntax       | Meaning                                             |
| ------------ | --------------------------------------------------- |
| `${1:name}`  | First editable placeholder, with a default value.   |
| `${2:value}` | Second editable placeholder.                        |
| `$0`         | Final cursor position after placeholder navigation. |

Some placeholders share the same tab-stop number. When this happens, editing one occurrence updates the linked occurrences.

For example, the class snippet reuses the constructor parameter name in the property assignment and action body.

### Recommended workflow

1. Insert the snippet.
2. Replace the first placeholder.
3. Press `Tab` to move to the next placeholder.
4. Review any linked occurrences.
5. Continue until the cursor reaches the final position.

## Configuration

The extension configures these editor settings for MSLC:

| Setting                       | Value  | Purpose                                      |
| ----------------------------- | ------ | -------------------------------------------- |
| `editor.tabCompletion`        | `on`   | Enables Tab-based snippet completion.        |
| `editor.snippetSuggestions`   | `top`  | Places snippets near the top of suggestions. |
| `editor.suggest.showSnippets` | `true` | Displays snippets in completion suggestions. |

These defaults are contributed through the extension's `package.json`.

## Snippet Availability

The extension registers its snippets through:

```text
snippets/
└── mslc.json
```

The registered snippet file contains 16 snippets and is associated with the `mslc` language.

There is also a separate `snippets/mslc.code-snippets` file containing duplicate `repeat` and `while` definitions. It is not currently registered through `package.json`, so it is not an additional source of available snippets.

## Related Documentation

- [README](../README.md) — Extension overview and getting started.
- [Features](FEATURES.md) — Language support capabilities.
- [Syntax Reference](SYNTAX.md) — MSLC language syntax.
- [Contributing](../CONTRIBUTING.md) — Development and contribution guidelines.

---

**MSLC Language Support**  
_Write MSLC with a more productive VS Code experience._
