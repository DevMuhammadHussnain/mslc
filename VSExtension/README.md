<div align="center">

# MSLC Language Support

### A smarter coding experience for the MSLC programming language.

**Syntax highlighting · Intelligent completion · Documentation · Diagnostics**

[Features](#-features) ·
[Quick Start](#-quick-start) ·
[Examples](#-language-examples) ·
[Snippets](#-code-snippets) ·
[Documentation](#-documentation) ·
[Development](#-development)

</div>

---

## Overview

**MSLC Language Support** brings language-aware editing capabilities for the MSLC programming language to Visual Studio Code.

It helps developers write, navigate, understand, and maintain `.mslc` source files through syntax highlighting, contextual suggestions, hover documentation, diagnostics, code actions, parameter inlay hints, and reusable snippets.

The extension is designed to make working with MSLC more productive while keeping the editing experience familiar to Visual Studio Code users.

## ✨ Features

| Feature                | Description                                                                                        |
| ---------------------- | -------------------------------------------------------------------------------------------------- |
| Syntax Highlighting    | Highlights MSLC declarations, keywords, strings, comments, operators, and constants.               |
| Intelligent Completion | Provides context-aware suggestions for functions, classes, objects, actions, and imported symbols. |
| Hover Documentation    | Displays information about built-ins, keywords, functions, classes, actions, and objects.          |
| Diagnostics            | Identifies supported language and semantic problems.                                               |
| Quick Fixes            | Offers code actions for supported diagnostics.                                                     |
| Parameter Inlay Hints  | Displays parameter-name hints at supported function call sites.                                    |
| Code Snippets          | Provides reusable templates for common MSLC constructs.                                            |
| Language Configuration | Includes comments, bracket matching, auto-closing pairs, and surrounding pairs.                    |

## 🚀 Quick Start

### Requirements

- Visual Studio Code `1.85.0` or later.
- The MSLC compiler/runtime installed separately if you want to execute programs.

> [!IMPORTANT]
> This extension provides editor support. It does not include the MSLC compiler or runtime.

### Open an MSLC File

1. Open a `.mslc` file in Visual Studio Code.
2. Make sure the language mode is set to **MSLC**.
3. Start writing MSLC code.
4. Use IntelliSense, hover documentation, snippets, and diagnostics while editing.

### File Extension

```text
.mslc
```

## 🧩 Language Examples

The following examples illustrate common MSLC constructs.

### Functions

```mslc
create a function called greet
    receive name
    show name
end

call greet with "World"
```

### Classes and Actions

```mslc
create a class called Person
    constructor
        receive name
        set self's name as name
    end

    action introduce
        show self's name
    end
end
```

### Objects

```mslc
create an object from Person called user
tell user to introduce
```

### Imports

```mslc
from Hello import function_name, var

call function_name with "Hello World"
show var
```

### Exporting

```mslc
export create a function called greet
    show "Hello World"
end
```

### Conditions

```mslc
if true then
    show "Condition is true"
end
```

### Repeat Loops

```mslc
repeat 3 times
    show "Repeating"
end
```

### While Loops

```mslc
while true do
    show "Running"
    break
end
```

> [!NOTE]
> These are illustrative language examples. Refer to the MSLC compiler documentation for authoritative language semantics and runtime behavior.

## ⚡ Intelligent Editing

### Context-Aware Completion

The completion provider offers suggestions based on the current editing context, including:

- Functions after `call`.
- Objects after `tell`.
- Actions after `tell objectName to`.
- Classes after `create an object from`.
- Properties after `set self's`.
- Modules after `from`.
- Available imported symbols after `import`.

### Hover Documentation

Hover over supported language elements to discover useful information without leaving the editor.

The extension provides documentation for built-ins, keywords, functions, classes, actions, and objects.

### Diagnostics and Quick Fixes

The extension reports supported problems and provides explanations through diagnostic messages.

Where an automatic correction is implemented, a quick fix can be accessed through the editor's lightbulb or Quick Fix menu.

### Parameter Inlay Hints

Parameter inlay hints make supported function calls easier to understand by displaying parameter names at call sites.

## 📝 Code Snippets

MSLC Language Support includes snippets for frequently used language constructs.

| Prefix        | Purpose                                |
| ------------- | -------------------------------------- |
| `class`       | Create a class                         |
| `constructor` | Create a constructor                   |
| `action`      | Create a class action                  |
| `noself`      | Create an action without implicit self |
| `function`    | Create a function                      |
| `receive`     | Receive parameters                     |
| `show`        | Display a value                        |
| `object`      | Create an object                       |
| `tell`        | Call an object's action                |
| `call`        | Call a function                        |
| `import`      | Import module symbols                  |
| `export`      | Export a function                      |
| `remember`    | Declare a variable                     |
| `set`         | Assign an object property              |
| `repeat`      | Create a repeat loop                   |
| `while`       | Create a while loop                    |

### Using Snippets

1. Open an `.mslc` file.
2. Type a snippet prefix.
3. Select the suggested snippet.
4. Use `Tab` to navigate through available placeholders.

## ⚙️ Language Configuration

The extension provides the following editor configuration:

| Configuration      | Support                    |
| ------------------ | -------------------------- |
| Line Comments      | `#`                        |
| Parentheses        | `()`                       |
| Brackets           | `[]`                       |
| Braces             | `{}`                       |
| Auto-closing Pairs | Brackets and double quotes |
| Surrounding Pairs  | Brackets and double quotes |

## 📚 Documentation

Explore the documentation for more detailed information.

| Document                                    | Description                                     |
| ------------------------------------------- | ----------------------------------------------- |
| **Features** (`docs/FEATURES.md`)           | Detailed overview of extension capabilities.    |
| **Syntax Reference** (`docs/SYNTAX.md`)     | Examples of supported MSLC language constructs. |
| **Snippets Reference** (`docs/SNIPPETS.md`) | Complete snippet prefix reference.              |
| **Contributing** (`CONTRIBUTING.md`)        | Development and contribution guidelines.        |
| **Changelog** (`CHANGELOG.md`)              | Project version history.                        |
| **License** (`LICENSE`)                     | MIT License.                                    |

## 🛠️ Development

Want to improve MSLC Language Support?

### Run the Extension Locally

1. Open the extension directory in Visual Studio Code.
2. Press `F5`.
3. Wait for the Extension Development Host to open.
4. Open an `.mslc` file.
5. Test the extension features.

### Development Guidelines

- Keep syntax highlighting aligned with MSLC syntax.
- Keep completion suggestions context-aware.
- Ensure hover information reflects actual language behavior.
- Update diagnostics when validation rules change.
- Keep snippets and documentation consistent with supported syntax.
- Test editor changes in the Extension Development Host.

See **CONTRIBUTING.md** (`CONTRIBUTING.md`) for more information.

## 🐛 Issues and Feedback

If you encounter a problem or have an improvement in mind, provide:

- A description of the problem.
- A minimal `.mslc` example.
- Expected behavior.
- Actual behavior.
- Relevant error messages.

Clear reproduction steps make issues easier to investigate.

## 📄 License

MSLC Language Support is distributed under the **MIT License**.

See **LICENSE** (`LICENSE`) for the complete license text.

---

<div align="center">

**Built for the MSLC programming language.**

_Making MSLC development better, one feature at a time._

</div>
