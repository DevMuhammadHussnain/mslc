# MSLC

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Language](https://img.shields.io/badge/Implementation-C99-blue.svg)](Interpreter/)
[![Editor](https://img.shields.io/badge/Editor-VS%20Code-007ACC.svg)](VSExtension/)

**MSLC** is an English-like programming language and development toolchain for learning how language implementations work.

This repository contains:

- **[`Interpreter/`](Interpreter/)** - the C99 lexer, recursive-descent parser, AST, module system, environment, and tree-walking interpreter.
- **[`VSExtension/`](VSExtension/)** - Visual Studio Code language support for `.mslc` files.

The implementation currently executes source directly. It does not emit native machine code or bytecode.

## Why MSLC

MSLC favors readable keywords and natural sentence structure:

The GitHub Actions workflow scans every Markdown file in the repository and generates colorized SVG previews for fenced MSLC examples. Expand **View/copy source** to access the original code.

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](docs/generated/mslc/readme-001.svg)

<details>
<summary>View/copy source</summary>

```mslc
# greet.mslc
create a function called greet
    receive name
    show "Hello, " + name
end

call greet with "World"
```

</details>
<!-- mslc-svg:end -->

```text
Hello, World
```

MSLC is suitable for programming-language education, small interpreter experiments, and learning the relationship between lexical analysis, parsing, AST evaluation, environments, and runtime behavior.

## Repository Layout

```text
mslc/
├── Interpreter/
│   ├── compiler/
│   │   ├── include/       # Public C interfaces
│   │   ├── src/           # Lexer, parser, AST, environment, interpreter, CLI
│   │   └── tests/         # C-based module and component tests
│   ├── Core/              # Additional module/import examples
│   ├── assets/            # Documentation artwork
│   ├── build/             # Local build outputs
│   └── Makefile
└── VSExtension/
    ├── syntaxes/          # TextMate grammar
    ├── snippets/          # VS Code snippets
    ├── docs/              # Extension feature and syntax documentation
    ├── extension.js       # Language providers
    └── package.json       # VS Code extension manifest
```

## Quick Start

### 1. Build the interpreter

Requirements:

- Linux or macOS
- `clang` or `gcc`
- `make`
- A C99 compiler
- Standard C math library

```bash
cd Interpreter
make
```

The executable is written to:

```text
Interpreter/build/mlsc
```

### 2. Run a program

```bash
cat > hello.mslc <<'EOF'
show "Hello, MSLC!"
EOF

./build/mlsc hello.mslc
```

Output:

```text
Hello, MSLC!
```

Only files ending in `.mslc` are accepted by the CLI.

### 3. Install locally

```bash
make install
```

This creates a symlink at `~/.local/bin/mlsc`. Ensure `~/.local/bin` is in `PATH`:

```bash
export PATH="$HOME/.local/bin:$PATH"
mlsc hello.mslc
```

### 4. Install the VS Code extension

Open `VSExtension/` in VS Code, press `F5`, and open an `.mslc` file in the Extension Development Host.

See [`VSExtension/README.md`](VSExtension/README.md) for features and development instructions.

## Language Overview

MSLC supports:

- Number, string, and boolean values
- Arithmetic and comparison expressions
- Logical operators
- `remember` declarations and assignment
- `if` / `otherwise` blocks
- Counted `repeat` and conditional `while` loops
- `break` and `continue`
- Functions with parameters and multiple return values
- Classes, constructors, objects, fields, and actions
- The `@noself` action annotation
- Module import/export
- Typed interactive input with `ask`
- Mathematical and number-analysis built-ins

### Minimal Examples

Variables and expressions:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](docs/generated/mslc/readme-002.svg)

<details>
<summary>View/copy source</summary>

```mslc
remember a as 10
remember b as 20
show a + b
```

</details>
<!-- mslc-svg:end -->

Conditions:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](docs/generated/mslc/readme-003.svg)

<details>
<summary>View/copy source</summary>

```mslc
if a is greater than 5 then
    show "large"
otherwise
    show "small"
end
```

</details>
<!-- mslc-svg:end -->

Loops:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](docs/generated/mslc/readme-004.svg)

<details>
<summary>View/copy source</summary>

```mslc
repeat 3 times
    show "repeat"
end

remember i as 0
while i is less than 3 do
    show i
    remember i as i + 1
end
```

</details>
<!-- mslc-svg:end -->

Functions:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](docs/generated/mslc/readme-005.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a function called add
    receive a, b
    return a + b
end

remember result as call add with 10, 20
show result
```

</details>
<!-- mslc-svg:end -->

Classes and objects:

<!-- mslc-svg:start -->
![MSLC syntax-highlighted example](docs/generated/mslc/readme-006.svg)

<details>
<summary>View/copy source</summary>

```mslc
create a class called Counter
    constructor
        remember value as 0
        set self's value as 0
    end

    action increment
        receive amount
        set self's value as self's value + amount
    end

    action get
        return self's value
    end
end

create an object from Counter called counter
tell counter to increment with 5
remember value as tell counter to get
show value
```

</details>
<!-- mslc-svg:end -->

For authoritative syntax and implementation details, read [`Interpreter/readme.md`](Interpreter/readme.md).

## Component Documentation

| Component | Documentation |
| --- | --- |
| Interpreter and language | [`Interpreter/readme.md`](Interpreter/readme.md) |
| VS Code extension | [`VSExtension/README.md`](VSExtension/README.md) |
| Extension features | [`VSExtension/docs/FEATURES.md`](VSExtension/docs/FEATURES.md) |
| Extension syntax reference | [`VSExtension/docs/SYNTAX.md`](VSExtension/docs/SYNTAX.md) |
| Extension snippets | [`VSExtension/docs/SNIPPETS.md`](VSExtension/docs/SNIPPETS.md) |

## Testing

Run the C regression suite from the interpreter directory:

```bash
cd Interpreter
make test
```

The Makefile compiles every `compiler/tests/module*_test.c` executable and runs it. Individual tests may also be built manually.

## Contributing

Before contributing:

1. Read the component documentation.
2. Keep lexer, parser, AST, and interpreter changes synchronized.
3. Add focused C tests for language behavior.
4. Update both implementation and VS Code language tooling when syntax changes.
5. Run `make test` and the extension locally in VS Code.

See [`VSExtension/CONTRIBUTING.md`](VSExtension/CONTRIBUTING.md) for editor contribution guidelines.

## License

The root project and both components are distributed under the [MIT License](LICENSE).
