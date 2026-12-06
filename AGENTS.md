# libarudeqt

The Qt companion to [libarude](https://github.com/arude/libarude): utilities
and helpers for C++ projects built on Qt.

## Namespace

libarudeqt's code lives in `arude::qt`, under libarude's root namespace
`arude` rather than a root of its own such as `arudeqt`; implementation
details go in `arude::qt::detail`. The two libraries are one API to their
users, split only so that a project without Qt need not build it.

Its headers live under `include/arude/qt/` and are included as
`"arude/qt/..."`, matching the namespace, so that neither a path nor a name
can clash with one of libarude's.

## Qt

Qt 6.8, the LTS release, is the floor, as it is for amps. Do not use API that
arrived after 6.8: CI builds against 6.8.3 and fails on it. Only Qt Core is
linked so far; a module the library starts to use goes into `find_package` in
`CMakeLists.txt` and into the `Install Qt` steps of the workflows together.

## Source file headers

Every new source file (`.hpp`, `.cpp`) starts with the header in
[`support/template_file_header.hpp`](support/template_file_header.hpp), which is
the canonical copy. Reproduced here for convenience — if the two ever disagree,
the file wins, and this block should be corrected to match:

```cpp
///
/// \file
/// \copyright Copyright 2026 Adrian Rudin (arude).
/// SPDX-License-Identifier: AGPL-3.0-or-later
///
/// libarudeqt is dual licensed. See LICENSE for the AGPLv3 terms, and
/// LICENSING.md for the alternative MIT license available by arrangement.
///
```

`\file` is load-bearing, not decoration: Doxygen only extracts namespace-scope
functions from a file that is itself documented. Drop it and the generated
documentation silently comes out empty.

Do not use the long FSF boilerplate. The SPDX identifier is the machine-readable
part and must stay exactly `AGPL-3.0-or-later`.

`support/` holds tooling and templates, not library code — keep it out of build
globs.

## Formatting

`.clang-format` is authoritative and documented inline. Requires clang-format 23
or newer. Do not hand-format around it — run `clang-format -i` instead.

`.clang-tidy` holds the static analysis config, including the naming rules that
mechanise part of `docs/cpp-conventions.md`. Those two must change together.

Note that it enables `InsertBraces` and `RemoveSemicolon`, so clang-format will
modify code, not just whitespace.

## C++ conventions

Imported below rather than linked, so the rules are in context while code is
being written and not only when it is reviewed:

@docs/cpp-conventions.md

## Reviewing

`.claude/skills/libarudeqt-review/` holds the review *procedure* — how to find
the changed files and what commands to run. The rules it checks against live
in this file, `docs/cpp-conventions.md`, and `.clang-format`. Keep it that way:
rules in one place, procedure in the skill.

## Licensing constraints

libarudeqt is dual licensed: AGPLv3 by default, MIT to individual licensees by
private arrangement. Two rules follow from that:

- **Never add an MIT license file to this repository.** A committed MIT text
  reads as a standing grant to everyone who clones, which destroys the point of
  the arrangement. The MIT option is described in `LICENSING.md` and granted per
  licensee, in writing.
- **Do not weaken the contribution terms in `README.md`.** They require
  contributors to grant relicensing rights. Without that, the first merged pull
  request makes it legally impossible to offer the whole library under MIT.

