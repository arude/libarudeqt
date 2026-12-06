# libarudeqt

[![build](https://github.com/arude/libarudeqt/actions/workflows/build.yml/badge.svg)](https://github.com/arude/libarudeqt/actions/workflows/build.yml)
[![tidy](https://github.com/arude/libarudeqt/actions/workflows/tidy.yml/badge.svg)](https://github.com/arude/libarudeqt/actions/workflows/tidy.yml)
[![checks](https://github.com/arude/libarudeqt/actions/workflows/checks.yml/badge.svg)](https://github.com/arude/libarudeqt/actions/workflows/checks.yml)
[![coverage](https://codecov.io/gh/arude/libarudeqt/graph/badge.svg)](https://codecov.io/gh/arude/libarudeqt)
[![docs](https://github.com/arude/libarudeqt/actions/workflows/docs.yml/badge.svg)](https://arude.github.io/libarudeqt/)
[![lines of code](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Farude.github.io%2Flibarudeqt%2Floc.json&query=%24.SUM.code&label=lines%20of%20code)](https://arude.github.io/libarudeqt/loc.html)
[![lines of test code](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Farude.github.io%2Flibarudeqt%2Floc-tests.json&query=%24.SUM.code&label=lines%20of%20test%20code)](https://arude.github.io/libarudeqt/loc.html)
[![license](https://img.shields.io/badge/license-AGPL--3.0--or--later-blue)](LICENSING.md)

The Qt companion to [libarude](https://github.com/arude/libarude): utilities
and helpers for C++ projects built on Qt. It shares libarude's namespace,
`arude`, so the two read as one library, split only so that a project without
Qt need not build this half.

> **Status: early.** So far there is only the build, and
> `arude/qt/path.hpp`, which converts paths between `QString` and
> `std::filesystem::path`.

The first work planned is the Qt half of libarude's Lua scripting, phase 6 of
libarude's
[script plan](https://github.com/arude/libarude/blob/master/docs/script-plan.md):
a GUI dispatcher on the Qt event loop, model mirrors, a Qt resource backend for
the virtual file system, and restricted QML for addons.

## Building

Requires CMake 4.2 or newer, Ninja, a C++23-capable compiler, and **Qt 6.8 or
newer**. Qt 6.8 is the LTS release, and the floor amps, the first consumer,
already sets for itself; CI builds against 6.8 so that nothing newer is relied
on by accident. Of Qt, only Qt Core is needed so far.

The first configure downloads [libarude](https://github.com/arude/libarude),
from its `master` branch, with the dependencies it fetches itself, and Catch2,
through [CPM](https://github.com/cpm-cmake/CPM.cmake), so it needs network
access; later ones do not. Qt is not downloaded: install it from your
distribution or with the Qt online installer, and if CMake does not find it,
point `CMAKE_PREFIX_PATH` at it.

libarude is built with its benchmarks and its tests off, since its own
repository runs those, and is otherwise left at its defaults. Its options, such
as `ARUDE_NO_CONFIG`, can be passed to this configure and reach it unchanged. A
project that adds libarude itself before libarudeqt keeps its own copy and its
own options. `ARUDE_CXX_STANDARD` is the one cache variable for both libraries,
so the two are always built at the same standard.

```sh
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

In-source builds are rejected, so configure into a separate directory. `build/`
and `build-*/` are gitignored.

### Running the tests

```sh
ctest --test-dir build --output-on-failure
```

Each scenario is registered with CTest individually. The test binary can also
be run directly, which gives Catch2's own filtering and reporting:

```sh
./build/libarudeqt_test              # Everything.
./build/libarudeqt_test "[path]"     # One tag.
./build/libarudeqt_test --list-tests # What is available.
```

On Windows Qt's `bin` directory has to be on `PATH`, at build time as well as
when the tests run: the build runs the test binary to list its scenarios.

### Measuring coverage

libarudeqt keeps its line coverage at 95% or above. The coverage workflow
measures it with GCC and [gcovr](https://gcovr.com); to do the same locally:

```sh
cmake -S . -B build-coverage -G Ninja -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Debug -DARUDE_QT_ENABLE_COVERAGE=ON
cmake --build build-coverage
ctest --test-dir build-coverage
gcovr --root . --exclude '.*/_deps/.*' --exclude 'test/.*' \
  --merge-lines --exclude-throw-branches \
  --print-summary --txt build-coverage/coverage.txt build-coverage
```

Only libarudeqt is instrumented, not libarude, whose own repository measures
it. `--merge-lines` counts a line once, covered if any template instance ran
it. `--exclude-throw-branches` leaves out the hidden exception edges GCC gives
most calls. Codecov marks down a line whose branches were not all taken, and
with those edges counted nearly every line that calls into Qt or the standard
library would be one; the 95% is gcovr's line figure.

Some lines are fine to leave uncovered: a `catch(...)` that only runs if
logging or formatting itself throws, code that ends the process (gcov never
writes its data), defensive checks an earlier check makes unreachable, and
lines gcov attributes to the wrong line number.

### Options

| Option | Default | Effect |
| --- | --- | --- |
| `ARUDE_CXX_STANDARD` | `26`, or `23` if the compiler cannot do 26 | Language standard, shared with libarude |
| `BUILD_TESTING` | `ON` | `OFF` skips the Catch2 download and the test target. libarude's tests are off either way |
| `ARUDE_QT_ENABLE_COVERAGE` | `OFF` | Adds `--coverage` instrumentation to libarudeqt, for the coverage job |
| `CMAKE_PREFIX_PATH` | — | Where to find Qt, if CMake does not on its own |
| `CMAKE_BUILD_TYPE` | — | `Debug` or `Release` |

### Documentation

Doxygen alone produces the full HTML site — no other tooling required:

```sh
doxygen
xdg-open docs/html/index.html
```

Graphviz is optional. With it you additionally get inheritance and dependency
diagrams; without it everything else is unchanged.

Undocumented public API is written to `docs/warnings.log` rather than stopping
the run, so the site is produced either way. The log is advisory locally, as
clang-tidy's warnings are; CI fails the docs job when it is not empty, which
holds the baseline at zero. The site is uploaded as an artifact on every push,
including when that check fails, and published to
[GitHub Pages](https://arude.github.io/libarudeqt/) from `master` once it
passes.

The published site has a
[lines-of-code page](https://arude.github.io/libarudeqt/loc.html), which the
README badges read. It counts C++ only: the library makes the headline number,
and test code is a number of its own, never included in it. To reproduce the
two numbers locally with [cloc](https://github.com/AlDanial/cloc):

```sh
cloc --include-lang='C++,C/C++ Header' include src
cloc --include-lang='C++,C/C++ Header' test
```

### Static analysis

`.clang-tidy` requires clang-tidy 23 and a compilation database, which the
build always generates:

```sh
clang-tidy -p build $(git ls-files 'src/*.cpp' 'test/*.cpp')
```

Warnings are advisory locally; CI adds `--warnings-as-errors='*'`. Mechanical
findings can be applied with `--fix`, though the result is worth reading before
committing. Suppress a justified exception in place with `// NOLINT(check-name)`
rather than loosening the config.

### Formatting

`.clang-format` is authoritative and requires clang-format 23 or newer:

```sh
clang-format -i $(git ls-files --cached --others --exclude-standard '*.hpp' '*.cpp')
```

`--others` includes files that are not committed yet; plain `git ls-files`
would silently skip them.

## License

libarudeqt is dual licensed.

**Open source use — GNU AGPLv3.** By default libarudeqt is available under the
GNU Affero General Public License, version 3 or later. See [LICENSE](LICENSE)
for the full terms. The AGPL permits commercial use, but it is strongly
copyleft: if you distribute software built on libarudeqt, **or** make it available
to users over a network, you must release the complete corresponding source of
that software under the AGPL as well.

**Proprietary use — MIT, by arrangement.** If the AGPL's copyleft does not suit
your project, I can grant you the same code under the MIT license instead. This
is not a standing offer to the public — it is negotiated per licensee, in
exchange for conditions or compensation. What I ask for varies: it might be a
payment, code sharing, an honourable mention, or nothing at all.

To discuss terms, contact **adrian@mav.ch**.

See [LICENSING.md](LICENSING.md) for how the two options relate.

## Contributing

Contributions are welcome. Because libarudeqt is also offered under a second,
non-AGPL license, I need to remain able to license the whole work under those
alternative terms — which is only possible if I hold or control the rights to
all of it.

By submitting a contribution you therefore agree that:

1. Your contribution is licensed to the public under the AGPLv3, and
2. You grant me a perpetual, worldwide, irrevocable, royalty-free right to also
   license your contribution under other terms, including the MIT license.

You keep the copyright to your own work; this is a grant of permission, not a
transfer of ownership. If you are not able to make that grant — for example
because your employer owns the code — please say so before opening a pull
request so we can find another way.

## Copyright

Copyright © 2026 Adrian Rudin (arude).
