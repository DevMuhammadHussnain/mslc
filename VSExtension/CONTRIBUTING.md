# Contributing to MSLC Language Support

Thank you for your interest in contributing to MSLC Language Support.

Contributions help improve the development experience for the MSLC programming language. This document explains the extension development workflow, contribution areas, quality guidelines, and issue reporting process.

## Contents

- [Project Overview](#project-overview)
- [Development Requirements](#development-requirements)
- [Getting Started](#getting-started)
- [Project Structure](#project-structure)
- [Contribution Areas](#contribution-areas)
- [Development Workflow](#development-workflow)
- [Code Quality Guidelines](#code-quality-guidelines)
- [Testing](#testing)
- [Documentation Guidelines](#documentation-guidelines)
- [Reporting Issues](#reporting-issues)
- [Feature Requests](#feature-requests)
- [Pull Request Checklist](#pull-request-checklist)

## Project Overview

MSLC Language Support provides Visual Studio Code integration for the MSLC programming language.

The extension contributes language recognition, syntax highlighting, language configuration, code snippets, and additional editor assistance.

The goal is to provide a consistent, productive, and reliable editing experience without changing the behavior or design of the MSLC language itself.

## Development Requirements

Before contributing, make sure you have:

- Visual Studio Code.
- Node.js, if required by the development workflow.
- Access to the MSLC Language Support extension source.
- A working MSLC compiler or interpreter for validating language examples when necessary.

## Getting Started

### 1. Open the Extension

Open the extension directory in Visual Studio Code.

### 2. Launch the Extension Development Host

Press `F5` to launch a separate Extension Development Host window.

This window loads the extension in a development environment.

### 3. Open an MSLC File

Create or open a file with the `.mslc` extension.

### 4. Test Your Changes

Verify the behavior of the feature you modified, including its interaction with other language features where relevant.

### 5. Reload After Changes

Use `Developer: Reload Window` or press `Cmd + R` in the Extension Development Host to reload the extension.

## Project Structure

The following is the main extension layout:

```text
mslc-language-support/
├── docs/
│   ├── FEATURES.md
│   ├── SNIPPETS.md
│   └── SYNTAX.md
├── images/
│   ├── icon.png
│   └── mslc.png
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
├── CHANGELOG.md
└── LICENSE
```

Some files have distinct responsibilities:

| File or directory             | Responsibility                                   |
| ----------------------------- | ------------------------------------------------ |
| `extension.js`                | Extension implementation and language tooling.   |
| `package.json`                | Extension metadata and contributed capabilities. |
| `syntaxes/`                   | TextMate grammar and syntax highlighting.        |
| `snippets/`                   | Code snippet definitions.                        |
| `language-configuration.json` | Language editor configuration.                   |
| `images/`                     | Extension and language imagery.                  |
| `docs/`                       | Feature, syntax, and snippet documentation.      |

## Contribution Areas

Contributions are welcome in the following areas.

### Syntax Highlighting

- Improve TextMate grammar rules.
- Correct highlighting inconsistencies.
- Support additional valid language constructs.
- Avoid highlighting ordinary text as language syntax.

### IntelliSense and Completions

- Improve completion relevance.
- Correct completion labels and insertion text.
- Improve contextual suggestions.
- Avoid suggesting invalid or unsupported syntax.

### Hover Documentation

- Improve descriptions and examples.
- Ensure documentation matches actual language behavior.
- Keep explanations concise and useful.

### Diagnostics and Quick Fixes

- Improve diagnostic accuracy.
- Reduce false positives.
- Provide useful diagnostic messages.
- Ensure quick fixes make valid and predictable changes.

### Parameter Inlay Hints

- Improve parameter information.
- Ensure hints appear in appropriate contexts.
- Avoid unnecessary visual clutter.

### Snippets

- Add useful code templates.
- Use meaningful placeholders.
- Keep generated code consistent with MSLC syntax.
- Update `docs/SNIPPETS.md` whenever registered snippets change.

### Documentation

- Improve clarity and navigation.
- Add accurate examples.
- Keep documentation synchronized with implementation.
- Correct outdated information.

## Development Workflow

A typical contribution follows this process:

1. Identify a specific issue or improvement.
2. Locate the relevant implementation file.
3. Understand the existing behavior before modifying it.
4. Make a focused change.
5. Test the change in the Extension Development Host.
6. Validate generated MSLC examples when relevant.
7. Update the relevant documentation.
8. Review the final changes for regressions.

Prefer small, understandable changes over broad rewrites.

## Code Quality Guidelines

### Preserve Existing Architecture

- Follow the existing implementation patterns.
- Avoid unnecessary structural changes.
- Keep related functionality consistent.
- Do not duplicate existing logic without a clear reason.

### Maintain Compatibility

- Respect the supported Visual Studio Code engine version.
- Avoid unnecessary dependencies.
- Do not introduce breaking changes without a clear reason.

### Keep Language Behavior Accurate

- Do not assume that a construct is supported merely because it resembles syntax from another language.
- Verify MSLC syntax against the actual compiler or interpreter.
- Keep completion, hover, diagnostics, snippets, and documentation consistent.

### Write Maintainable Code

- Use descriptive identifiers.
- Keep functions focused.
- Handle unexpected input safely.
- Avoid unnecessary complexity.
- Follow the existing JavaScript style.

## Testing

Test the specific behavior affected by your contribution.

| Area                   | Suggested validation                          |
| ---------------------- | --------------------------------------------- |
| Language recognition   | Open a `.mslc` file.                          |
| Syntax highlighting    | Inspect valid and invalid language examples.  |
| Completions            | Trigger suggestions in relevant contexts.     |
| Hover                  | Hover over supported language elements.       |
| Diagnostics            | Test valid and invalid code.                  |
| Quick fixes            | Verify the resulting code.                    |
| Inlay hints            | Inspect function and action calls.            |
| Snippets               | Insert snippets and navigate placeholders.    |
| Language configuration | Test comments, brackets, and editor behavior. |

### Regression Testing

After modifying shared functionality, verify that related features continue to work.

For example, changes to completion logic should not unintentionally affect hover documentation or parameter hints.

## Documentation Guidelines

Documentation is part of the extension's public interface.

When changing functionality:

- Update the relevant Markdown documentation.
- Use valid MSLC examples.
- Explain limitations where necessary.
- Keep examples consistent with actual compiler behavior.
- Verify relative documentation links.
- Avoid claiming support for unimplemented features.

Main documentation:

- `README.md` — Project overview and getting started.
- `docs/FEATURES.md` — Extension feature guide.
- `docs/SYNTAX.md` — MSLC syntax reference.
- `docs/SNIPPETS.md` — Snippet reference.
- `CHANGELOG.md` — Release history.

## Reporting Issues

When reporting a bug, include as much of the following information as possible:

- Visual Studio Code version.
- MSLC Language Support version.
- Operating system.
- A minimal `.mslc` reproduction.
- Expected behavior.
- Actual behavior.
- Steps to reproduce.
- Relevant error messages or logs.
- Screenshots, when they clarify the issue.

A minimal reproduction makes problems easier to identify and resolve.

## Feature Requests

When proposing a feature, explain:

1. The problem it addresses.
2. The expected behavior.
3. A practical example.
4. Why the feature belongs in MSLC Language Support.
5. Any compatibility considerations.

Feature proposals should remain consistent with MSLC language design and the extension's purpose.

## Pull Request Checklist

Before submitting a contribution, verify the following:

- [ ] The change has a clear purpose.
- [ ] Existing architecture is preserved where practical.
- [ ] No unnecessary dependencies were introduced.
- [ ] The affected feature was tested.
- [ ] Related functionality was checked for regressions.
- [ ] MSLC examples are valid.
- [ ] Documentation was updated where necessary.
- [ ] No unsupported behavior is documented as implemented.
- [ ] The final changes are focused and understandable.

## Final Note

Thank you for helping improve MSLC Language Support.

Every focused improvement contributes to a more reliable and productive development environment for MSLC.
