# Changelog

All notable changes to **MSLC Language Support** are documented in this file.

This changelog records extension releases and their user-facing changes.

The format is inspired by [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## Contents

- [Version 0.0.1](#001---initial-development-release)
- [Changelog Guidelines](#changelog-guidelines)
- [Versioning](#versioning)

---

## 0.0.1 - Initial Development Release

The initial development release of MSLC Language Support.

### Added

#### Language Recognition

- Added MSLC language identification.
- Added `.mslc` file extension association.
- Added language configuration.

#### Syntax Highlighting

- Added TextMate grammar support.
- Added MSLC syntax highlighting.

#### Editor Intelligence

- Added contextual completion support.
- Added hover documentation.
- Added diagnostic reporting and explanations.
- Added supported quick fixes.
- Added parameter inlay hints.

#### Code Snippets

- Added MSLC code snippets for common language constructs.
- Added templates for classes, constructors, actions, and functions.
- Added snippets for object creation and method calls.
- Added snippets for imports and exported functions.
- Added variable, output, assignment, and loop snippets.

#### Extension Presentation

- Added extension Marketplace icon.
- Added MSLC language icon.

#### Documentation

- Added project README.
- Added feature documentation.
- Added language syntax reference.
- Added snippet reference.
- Added contribution guidelines.
- Added changelog.

---

## Changelog Guidelines

Future changes should be documented under the appropriate release version.

Use the following categories where applicable:

| Category   | Meaning                              |
| ---------- | ------------------------------------ |
| Added      | New functionality.                   |
| Changed    | Changes to existing functionality.   |
| Deprecated | Functionality scheduled for removal. |
| Removed    | Removed functionality.               |
| Fixed      | Bug fixes.                           |
| Security   | Security-related improvements.       |

### Writing Good Entries

- Describe changes from the user's perspective.
- Keep entries specific and understandable.
- Mention important compatibility changes.
- Avoid documenting internal refactoring unless it has a meaningful impact.
- Group related changes under appropriate categories.
- Do not add changes that have not actually been released.

### Example Entry

```md
## X.Y.Z - YYYY-MM-DD

### Added

- Describe a new feature.

### Changed

- Describe an existing behavior that changed.

### Fixed

- Describe a resolved issue.
```

Replace the example version and date with the actual release information.

---

## Versioning

The extension declares its version in `package.json`.

Follow the project's chosen release policy and keep the changelog version synchronized with the published extension version.

A version change should reflect the scope and compatibility impact of the release.

---

**MSLC Language Support**  
_Language tooling for a better MSLC development experience._
