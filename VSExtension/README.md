# MSLC Language Support for Visual Studio Code

**MSLC Language Support** adds syntax highlighting and language-aware editing tools for `.mslc` source files in Visual Studio Code.

The extension is an editor integration for the MSLC interpreter. It does not build or execute `.mslc` programs itself.

## Contents

- [Features](#features)
- [Requirements](#requirements)
- [Quick Start](#quick-start)
- [Installing for Development](#installing-for-development)
- [Language Features](#language-features)
- [Snippets](#snippets)
- [Commands and Configuration](#commands-and-configuration)
- [Project Structure](#project-structure)
- [Development](#development)
- [Testing the Extension](#testing-the-extension)
- [Compatibility](#compatibility)
- [Known Limitations](#known-limitations)
- [Documentation](#documentation)
- [License](#license)

## Features

| Feature | Description |
| --- | --- |
| Syntax highlighting | TextMate scopes for MSLC keywords, declarations, constants, comments, strings, numbers, and operators |
| Context-aware completions | Suggestions for functions, classes, objects, actions, properties, modules, and imported names |
| Hover documentation | Information for keywords and built-in functions |
| Diagnostics | Document-level checks for supported syntax and declaration problems |
| Quick fixes | Code actions for selected diagnostics |
| Parameter hints | Inlay parameter names for supported function and action calls |
| Folding | Folding ranges for MSLC blocks |
| Document symbols | Navigable functions, classes, actions, objects, and variables |
| Definition and reference providers | Navigation between recognized declarations and usages |
| Code snippets | Templates for the most common language constructs |
| Language configuration | Comments, brackets, parentheses, quotes, indentation support, and editor defaults |

## Requirements

- Visual Studio Code `1.85.0` or newer
- The MSLC interpreter installed separately to execute programs

The extension is loaded through a VS Code language contribution for the `mslc` language ID.

## Quick Start

1. Open `VSExtension/` in VS Code.
2. Press `F5` to launch the Extension Development Host.
3. Create or open a file with the `.mslc` extension.
4. Confirm that VS Code has selected **MSLC** as the language mode.
5. Enter MSLC code and use completion, hover, diagnostics, and snippets.

The extension activates automatically for documents whose language ID is `mslc`.

## Installing for Development

From this directory:

```bash
code --extensionDevelopmentPath="$PWD"
```

For repeatable local testing, open the directory and start debugging:

```text
Run and Debug
  -> F5
```

The launch configuration is in `.vscode/launch.json`.

To package or publish the extension, VS Code tooling such as `vsce` may be used. A package script is not currently declared in `package.json`.

## Language Features

### Syntax Highlighting

The TextMate grammar is registered at:

```text
syntaxes/mslc.tmLanguage.json
```

It colors:

- Keywords and declarations
- Function, class, object, and action names
- Strings and numbers
- Comments
- Boolean constants
- Arithmetic and comparison operators
- Logical operators
- `@noself` annotations

Example:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/vsextension-readme-001.svg)

<details>
<summary>View/copy source</summary>

```mslc
# Greeting function
create a function called greet
    receive name
    show "Hello, " + name
end

call greet with "MSLC"
```

</details>
<!-- mslc-svg:end -->

### Intelligent Completion

The completion provider scans the active document and can suggest symbols in context:

| Cursor context | Suggestions |
| --- | --- |
| `call` | User-defined functions and relevant built-ins |
| `tell` | Recognized object variables |
| `tell object to` | Actions associated with the object's class |
| `create an object from` | Recognized class names |
| `set` or `set self's` | Recognized fields |
| `from` | Module names |
| `import` | Exported or recognized module symbols |

Completion behavior is document-aware and updates as declarations are recognized.

### Hover Documentation

Place the cursor over a supported keyword or built-in to display a Markdown description.

For example, hovering over `call`, `sqrt`, `factorial`, `tell`, or `constructor` displays usage and argument information when available.

### Diagnostics and Quick Fixes

The extension provides diagnostic collection for supported language problems. Where a correction is available, use the VS Code lightbulb or **Quick Fix** menu.

Diagnostic behavior is intentionally limited to implemented editor checks. It should not be treated as a complete static compiler.

### Inlay Hints

Parameter inlay hints show recognized parameter names at supported call sites:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/vsextension-readme-002.svg)

<details>
<summary>View/copy source</summary>

```mslc
call add with 10, 20
tell counter to increment with 5
```

</details>
<!-- mslc-svg:end -->

Inlay hints are enabled by the default `[mslc]` editor settings in `package.json`.

### Navigation

The extension includes providers for:

- Document symbols
- Definitions
- References
- Folding ranges

These providers work from textual document analysis and recognized declarations. They do not execute MSLC code.

## Snippets

Installed snippets are loaded from `snippets/mslc.json`.

| Prefix | Inserts |
| --- | --- |
| `remember` | Variable declaration |
| `show` | Output statement |
| `if` | Conditional block |
| `otherwise` | Alternative block |
| `repeat` | Counted loop |
| `while` | Conditional loop |
| `break` | Loop break |
| `continue` | Loop continue |
| `function` | Function declaration |
| `receive` | Parameter declaration |
| `call` | Function call |
| `return` | Return statement |
| `class` | Class declaration |
| `constructor` | Constructor block |
| `action` | Class action |
| `noself` | `@noself` action |
| `object` | Object creation |
| `tell` | Action call |
| `set` | Member assignment |
| `import` | Module import |
| `export` | Export declaration |
| `ask` | Typed input |

To use a snippet:

1. Type the prefix.
2. Select the completion.
3. Press `Tab` to move through placeholders.

See [`docs/SNIPPETS.md`](docs/SNIPPETS.md) for details.

## Commands and Configuration

The extension currently contributes language features through `package.json`; it does not define an additional command palette command.

Default editor settings for MSLC:

```json
{
  "[mslc]": {
    "editor.tabCompletion": "on",
    "editor.snippetSuggestions": "top",
    "editor.suggest.showSnippets": true,
    "editor.inlayHints.enabled": "on"
  }
}
```

Language configuration in `language-configuration.json` provides:

- `#` line comments
- Parenthesis, bracket, and brace matching
- Auto-closing pairs
- Surrounding pairs
- Double-quote support

## Project Structure

```text
VSExtension/
├── .vscode/
│   └── launch.json
├── docs/
│   ├── FEATURES.md
│   ├── SNIPPETS.md
│   └── SYNTAX.md
├── images/
├── snippets/
│   ├── mslc.json
│   └── mslc.code-snippets
├── syntaxes/
│   └── mslc.tmLanguage.json
├── extension.js
├── language-configuration.json
├── package.json
├── README.md
├── CONTRIBUTING.md
└── CHANGELOG.md
```

### Key Files

| File | Purpose |
| --- | --- |
| `extension.js` | Registers providers and implements document analysis |
| `package.json` | Extension metadata and VS Code contributions |
| `syntaxes/mslc.tmLanguage.json` | Syntax highlighting grammar |
| `snippets/mslc.json` | VS Code snippets |
| `language-configuration.json` | Editor behavior |
| `docs/` | Detailed feature, syntax, and snippet documentation |

## Development

### Run Locally

1. Open `VSExtension/` in VS Code.
2. Press `F5`.
3. Open an `.mslc` file in the Extension Development Host.
4. Modify `extension.js`, grammar, snippets, or configuration.
5. Reload the Extension Development Host after changes.

### Reload

Use **Developer: Reload Window** or restart the `F5` debug host after source changes.

### Contribution Areas

- Improve TextMate grammar coverage
- Increase completion accuracy
- Improve hover documentation
- Refine diagnostics and quick fixes
- Improve parameter hints and navigation
- Add snippets and examples
- Keep behavior aligned with the interpreter

Read [`CONTRIBUTING.md`](CONTRIBUTING.md) before making changes.

## Testing the Extension

This repository does not currently declare an automated VS Code extension test suite or npm test script. Validate changes by running the extension in the Extension Development Host.

Use a sample document covering:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](../docs/generated/mslc/vsextension-readme-003.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called add
    receive left, right
    return left + right
end

create a class called Counter
    constructor
        set self's value as 0
    end

    action increment
        receive amount
        set self's value as self's value + amount
    end
end

create an object from Counter called counter
tell counter to increment with 5
remember total as call add with 10, 20
show total
```

</details>
<!-- mslc-svg:end -->

Verify:

- Keywords and declarations are highlighted
- Function and class completions appear
- Object action completion appears after `tell`
- Hover documentation appears for built-ins
- Parameter hints identify call parameters
- Document symbols and folding are navigable
- Diagnostics and quick fixes are accurate
- Snippets expand and placeholders advance with `Tab`

For semantic validation, run matching examples through `../Interpreter/build/mlsc`.

## Compatibility

| Item | Value |
| --- | --- |
| Extension name | `MSLC Language Support` |
| Language ID | `mslc` |
| File extension | `.mslc` |
| Minimum VS Code | `1.85.0` |
| Main module | `extension.js` |
| License | MIT |

## Known Limitations

- Document analysis is based on text scanning, not a full VS Code language server.
- Completion and navigation are approximations of interpreter semantics.
- Diagnostics do not replace parser and runtime validation.
- Module resolution in the editor does not execute module code.
- Valid language syntax must be cross-checked against the interpreter implementation.

## Documentation

| Document | Description |
| --- | --- |
| [`docs/FEATURES.md`](docs/FEATURES.md) | Feature architecture and behavior |
| [`docs/SYNTAX.md`](docs/SYNTAX.md) | Supported syntax examples |
| [`docs/SNIPPETS.md`](docs/SNIPPETS.md) | Snippet reference |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | Development and contribution workflow |
| [`CHANGELOG.md`](CHANGELOG.md) | Release history |
| [`../Interpreter/readme.md`](../Interpreter/readme.md) | Interpreter and language reference |

## License

MSLC Language Support is distributed under the MIT License. See [`LICENSE`](LICENSE).
