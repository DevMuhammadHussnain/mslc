<div align="center">

# MSLC Language Support

### Feature Documentation

A technical overview of the language intelligence and editing capabilities provided by the MSLC VS Code extension.

</div>

---

## Table of Contents

- [Overview](#overview)
- [Language Recognition](#1-language-recognition)
- [Syntax Highlighting](#2-syntax-highlighting)
- [Intelligent Completion](#3-intelligent-completion)
- [Hover Documentation](#4-hover-documentation)
- [Diagnostics](#5-diagnostics)
- [Code Actions and Quick Fixes](#6-code-actions-and-quick-fixes)
- [Parameter Inlay Hints](#7-parameter-inlay-hints)
- [Code Snippets](#8-code-snippets)
- [Language Configuration](#9-language-configuration)
- [Feature Architecture](#10-feature-architecture)
- [Limitations and Scope](#11-limitations-and-scope)

---

## Overview

MSLC Language Support provides language-aware editing features for the MSLC programming language in Visual Studio Code.

The extension is designed to improve the developer experience through syntax recognition, contextual suggestions, documentation, diagnostics, and reusable code templates.

Its functionality is implemented through the Visual Studio Code Extension API, TextMate grammar definitions, language configuration, and registered language providers.

### Feature Summary

| Feature              | Implementation                 |
| -------------------- | ------------------------------ |
| Language recognition | VS Code language contribution  |
| Syntax highlighting  | TextMate grammar               |
| Completion           | Completion provider            |
| Hover documentation  | Hover provider                 |
| Diagnostics          | Document validation            |
| Quick fixes          | Code action provider           |
| Parameter hints      | Inlay hints provider           |
| Snippets             | Registered snippet definitions |
| Editor behavior      | Language configuration         |

---

## 1. Language Recognition

The extension registers MSLC as a programming language.

| Property            | Value     |
| ------------------- | --------- |
| Language ID         | `mslc`    |
| Display name        | `MSLC`    |
| File extension      | `.mslc`   |
| VS Code requirement | `^1.85.0` |

### Supported Files

```text
program.mslc
main.mslc
modules/
    hello.mslc
    utilities.mslc
```

When a supported file is opened, Visual Studio Code associates it with the MSLC language configuration and its registered language features.

---

## 2. Syntax Highlighting

Syntax highlighting is provided through a TextMate grammar.

The grammar recognizes common MSLC language constructs and assigns scopes that Visual Studio Code themes can use to colorize source code.

### Highlighted Elements

| Category          | Examples                              |
| ----------------- | ------------------------------------- |
| Keywords          | `create`, `called`, `receive`, `show` |
| Functions         | Function declarations and calls       |
| Classes           | Class declarations                    |
| Actions           | Action declarations                   |
| Objects           | Object creation and references        |
| Strings           | `"Hello World"`                       |
| Comments          | `# Comment`                           |
| Numbers           | `10`, `20`, `3.14`                    |
| Operators         | Arithmetic and comparison operators   |
| Logical operators | `and`, `or`, `not`                    |
| Constants         | `true`, `false`, `null`, `none`       |
| Annotations       | Recognized annotation syntax          |
| Identifiers       | Names of language elements            |

### Example

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-001.svg)

<details>
<summary>View/copy source</summary>

```mslc
# A simple MSLC function

create a function called greet
    receive name
    show "Hello World"
end

call greet with "MSLC"
```

</details>
<!-- mslc-svg:end -->

### Grammar Scope

The grammar uses the following scope name:

```text
source.mslc
```

The grammar file is located at:

```text
syntaxes/mslc.tmLanguage.json
```

> [!NOTE]
> TextMate highlighting is a lexical editor feature. Syntax coloring alone does not guarantee that a program is semantically valid or executable.

---

## 3. Intelligent Completion

The completion provider offers suggestions based on the current source document and editing context.

Instead of displaying only generic suggestions, it recognizes common MSLC statement patterns.

### Context-Aware Suggestions

| Context                 | Suggested Items                    |
| ----------------------- | ---------------------------------- |
| `call`                  | Available functions                |
| `tell`                  | Available objects                  |
| `tell objectName to`    | Actions associated with the object |
| `create an object from` | Available classes                  |
| `set self's`            | Recognized class properties        |
| `from`                  | Available module names             |
| `import`                | Available exported symbols         |

### Function Completion

Given an available function, typing:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-002.svg)

<details>
<summary>View/copy source</summary>

```mslc
call
```

</details>
<!-- mslc-svg:end -->

can provide function suggestions.

### Object Completion

After typing:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-003.svg)

<details>
<summary>View/copy source</summary>

```mslc
tell
```

</details>
<!-- mslc-svg:end -->

the completion provider can suggest recognized objects.

### Action Completion

For an object:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-004.svg)

<details>
<summary>View/copy source</summary>

```mslc
tell user to
```

</details>
<!-- mslc-svg:end -->

the provider can suggest actions associated with its class.

### Class Completion

When creating an object:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-005.svg)

<details>
<summary>View/copy source</summary>

```mslc
create an object from
```

</details>
<!-- mslc-svg:end -->

the provider can suggest recognized classes.

### Import Completion

The extension supports completion for module names and imported symbols, including comma-separated import declarations.

Example:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-006.svg)

<details>
<summary>View/copy source</summary>

```mslc
from Hello import function_name, var
```

</details>
<!-- mslc-svg:end -->

### Completion Design Goals

- Use the current editing context.
- Suggest relevant language elements.
- Respect recognized declarations and imports.
- Reduce unnecessary manual typing.
- Make common MSLC statements easier to discover.

---

## 4. Hover Documentation

The hover provider displays contextual documentation when the cursor is placed over supported language elements.

### Supported Elements

| Element   | Information                         |
| --------- | ----------------------------------- |
| Built-ins | Signature, description, and usage   |
| Keywords  | Keyword documentation               |
| Functions | Parameters and usage                |
| Classes   | Class information and actions       |
| Actions   | Owning class, parameters, and usage |
| Objects   | Associated class and usage          |

### Example

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-007.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called greet
    receive name
    show name
end

call greet with "World"
```

</details>
<!-- mslc-svg:end -->

Hovering over supported function references can display information about the function and its parameters.

### Why Hover Documentation Matters

- Understand unfamiliar code.
- Inspect function parameters.
- Discover class actions.
- Learn built-in functionality.
- Reduce the need to search through source files.

---

## 5. Diagnostics

Diagnostics identify supported problems in MSLC source documents.

The extension analyzes source code and reports issues through the standard VS Code diagnostic interface.

### Diagnostic Categories

The implementation includes validation for supported language constructs, declarations, identifiers, and calls.

Examples of areas covered include:

- Invalid or incomplete statements.
- Declaration-related problems.
- Unrecognized identifiers.
- Invalid function and action usage.
- Structural and control-flow-related validation.
- Other supported language-specific validation rules.

### Diagnostic Presentation

A diagnostic can include:

| Field    | Purpose                                 |
| -------- | --------------------------------------- |
| Severity | Error, warning, or information          |
| Code     | Identifies the diagnostic               |
| Message  | Describes the reported problem          |
| Range    | Identifies the relevant source location |

### Example

An invalid condition can be reported when the language requires a Boolean expression but receives an unsupported value.

Diagnostics are displayed through the editor's normal error and warning decorations.

### Diagnostic Hover

Hovering over a diagnostic can display:

- Severity.
- Diagnostic code.
- Problem description.
- Explanation.

This makes diagnostics more useful than a short error message alone.

---

## 6. Code Actions and Quick Fixes

The extension registers a code action provider for supported diagnostics.

Code actions allow developers to apply available corrections directly from the editor.

### Accessing Quick Fixes

1. Open an `.mslc` file.
2. Place the cursor on a diagnostic.
3. Open the lightbulb or Quick Fix menu.
4. Select an available correction.

### Design Goals

- Reduce repetitive manual corrections.
- Make common fixes easier to discover.
- Connect diagnostics with actionable editor assistance.

> [!NOTE]
> Quick fixes are available only for diagnostics for which the extension implements a corresponding code action.

---

## 7. Parameter Inlay Hints

Parameter inlay hints provide additional context at supported function call sites.

They can display parameter names without modifying the actual source code.

### Example Concept

A function with parameters can be easier to understand when its argument positions are accompanied by parameter-name hints.

Inlay hints are editor decorations; they are not inserted into the source file.

### Configuration

The extension configures inlay hints for MSLC documents through its language-specific configuration defaults.

---

## 8. Code Snippets

The extension includes reusable templates for common MSLC constructs.

### Available Prefixes

| Prefix        | Purpose                      |
| ------------- | ---------------------------- |
| `class`       | Class declaration            |
| `constructor` | Constructor                  |
| `action`      | Class action                 |
| `noself`      | Action without implicit self |
| `function`    | Function declaration         |
| `receive`     | Receive parameters           |
| `show`        | Display a value              |
| `object`      | Create an object             |
| `tell`        | Call an object's action      |
| `call`        | Call a function              |
| `import`      | Import module symbols        |
| `export`      | Export a function            |
| `remember`    | Declare a variable           |
| `set`         | Set an object property       |
| `repeat`      | Repeat loop                  |
| `while`       | While loop                   |

### Using a Snippet

1. Open an MSLC source file.
2. Type a registered snippet prefix.
3. Select the matching completion.
4. Navigate through placeholders using `Tab`.

The snippet definitions are registered from:

```text
snippets/mslc.json
```

---

## 9. Language Configuration

The language configuration defines basic editing behavior for MSLC documents.

### Comments

MSLC line comments use:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../../docs/generated/mslc/vsextension-docs-features-008.svg)

<details>
<summary>View/copy source</summary>

```mslc
# This is a comment
```

</details>
<!-- mslc-svg:end -->

### Bracket Pairs

The extension configures:

| Opening | Closing |
| ------- | ------- |
| `(`     | `)`     |
| `[`     | `]`     |
| `{`     | `}`     |

### Auto-Closing and Surrounding Pairs

The configuration supports brackets and double quotation marks.

These features help maintain balanced delimiters while writing code.

### Configuration File

```text
language-configuration.json
```

---

## 10. Feature Architecture

The extension organizes language support using separate VS Code contribution points and providers.

### Main Components

```text
mslc-language-support/
│
├── extension.js
│
├── package.json
│
├── language-configuration.json
│
├── syntaxes/
│   └── mslc.tmLanguage.json
│
├── snippets/
│   └── mslc.json
│
├── images/
│   ├── icon.png
│   └── mslc.png
│
└── docs/
    ├── FEATURES.md
    ├── SYNTAX.md
    └── SNIPPETS.md
```

### Responsibilities

| Component                     | Responsibility                                      |
| ----------------------------- | --------------------------------------------------- |
| `extension.js`                | Registers language providers and extension behavior |
| `package.json`                | Declares extension metadata and contributions       |
| `mslc.tmLanguage.json`        | Defines syntax highlighting patterns                |
| `language-configuration.json` | Defines basic editor behavior                       |
| `mslc.json`                   | Defines reusable code snippets                      |

### Provider-Based Design

The extension uses VS Code language providers for editor intelligence.

This separates language-specific behavior into features such as completion, hover information, code actions, and inlay hints.

---

## 11. Limitations and Scope

MSLC Language Support is an editor extension, not the MSLC compiler.

### What the Extension Provides

- Language recognition.
- Syntax highlighting.
- Contextual code suggestions.
- Hover documentation.
- Supported source diagnostics.
- Supported quick fixes.
- Parameter inlay hints.
- Code snippets.
- Basic language editing behavior.

### What Requires the MSLC Compiler/Runtime

- Executing MSLC programs.
- Runtime evaluation.
- Actual program output.
- Runtime error reporting.
- Compiler-level validation and behavior.

The accuracy of editor suggestions and diagnostics depends on the language information recognized by the extension.

---

## Related Documentation

- [README](../README.md)
- [Syntax Reference](SYNTAX.md)
- [Snippets Reference](SNIPPETS.md)
- [Contributing](../CONTRIBUTING.md)
- [Changelog](../CHANGELOG.md)
- [License](../LICENSE)

---

<div align="center">

**MSLC Language Support**

_Better tooling for a better MSLC development experience._

</div>
