# CMake And Toolchain Decisions

Use this guide for build-system edits, compiler selection, C++ modules, and
standard-library integration failures. Canonical rules: `BLD-*` and `MOD-009`
through `MOD-012`.

For a combined generated-project shape, use
[`PROJECT_CMAKE_BASELINE.md`](PROJECT_CMAKE_BASELINE.md).

## Project-owned build and test tooling

Follow EFF-011/012 in C++ consumer projects. Reuse existing CMake/CTest
targets and commands; use native C++ for necessary reusable tools and
generators, and Qt Test/QML Test for applicable Qt coverage. Do not add
agent-authored Python scripts, inline Python or Python runtime requirements
for build/test helpers, even temporarily, without explicit scoped approval.
Thin platform launchers may invoke existing tools; do not hide substantial
logic in shell or CMake. Existing approved external tools are not forbidden.
Do not replace existing unrelated tooling or add a new tool merely to
perform one check. Review the actual diff and new dependencies at delivery.

## Supported Architecture

```text
Compiler with project-module support
  + CMake 3.30+
  + Ninja 1.11+
  + selected C++20/23/26 language level
  + standard-library headers
= deterministic project-module build
```

The historical reference executable deliberately uses standard headers.
The copy-ready starter and Qt baseline use `import std;` with CMake 4.5+,
Ninja, and a qualified compiler, library and target SDK;
see [`IMPORT_STD_CMAKE45.md`](IMPORT_STD_CMAKE45.md).

Do not introduce automatic, strict, or fallback modes to silently change
standard-library delivery. One source path per project is easier to understand,
build, test, and reproduce.

Language mode is not a library feature guarantee. See
[`CPP20_26_FEATURES.md`](CPP20_26_FEATURES.md) and rule `FEAT-001`:
probe the actual compiler, standard-library headers, feature-test macros
and linked runtime before selecting optional C++23/26 APIs. CMake 4.5's
non-experimental `import std;` support does not manufacture missing library APIs.

## Standard Headers Inside Project Modules

The project module remains a module; only the standard library is textual:

```cpp
module;

#include <print>
#include <string>

export module project.output;

export namespace project::output {
void printMessage(const std::string& message);
}
```

Standard headers must appear in the global module fragment. They must not be
included after the named module declaration.

## CMake 4.5: Qualified `import std;`

The old `CMAKE_EXPERIMENTAL_CXX_IMPORT_STD` UUID and
`CMAKE_CXX_COMPILER_IMPORT_STD` / `CMAKE_CXX_MODULE_STD` /
target `CXX_MODULE_STD` mechanisms are not used on CMake 4.5.
The compiler/stdlib must have discoverable module metadata and the target
must enable `CXX_SCAN_FOR_MODULES` with Ninja. Scanning alone does not
turn ordinary header includes into imports.

`CMAKE_CXX_STDLIB_MODULES_JSON` is a **new**, optional CMake 4.5 metadata-path
override; it is not an experimental gate. Use it only with a verified installed
file if compiler discovery fails, never by guessing or repairing vendor files.

Consult [`IMPORT_STD_CMAKE45.md`](IMPORT_STD_CMAKE45.md) for the official
toolchain matrix, Ubuntu caveat, a working-shaped standalone probe, and
required clean build and tests. Do not migrate existing code without
explicit authorization.

## Optional Pre-Safety

For compiler-assisted safety without changing the language standard, use
[Pre-Safety](PRE_SAFETY.md) (BLD-018–BLD-019). The copy-ready module is
`cmake/AimcppPreSafety.cmake`. Apply it explicitly to owned targets and
qualify the selected compiler, frontend, STL and module configuration.

## Project Language Baseline

For a new C++26 project, establish the standard before creating any targets:

```cmake
cmake_minimum_required(VERSION 4.5)
project(ProjectName LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
```

`CMAKE_CXX_STANDARD` initializes the `CXX_STANDARD` property of targets
created afterward. `CMAKE_CXX_STANDARD_REQUIRED` prevents standard decay, and
`CMAKE_CXX_EXTENSIONS OFF` selects the non-extension dialect. This project-wide
default does not replace target usage requirements: reusable libraries still
publish their language requirement with `target_compile_features`, while
module-producing/consuming targets enable `CXX_SCAN_FOR_MODULES` explicitly.
The starter at `examples/import-std-starter/` is the canonical copy-ready
reference. Do not use `CMAKE_CXX_FLAGS` to force a standard.

## Target-Based CMake

```cmake
add_library(project_core)

target_compile_features(project_core PUBLIC cxx_std_26)

target_sources(project_core
    PUBLIC
        FILE_SET CXX_MODULES
        FILES src/project/project.cppm
    PRIVATE
        src/project/project.cpp
)

set_property(TARGET project_core PROPERTY CXX_SCAN_FOR_MODULES ON)
```

Consumers link the owning target and use `import project.name;`. Do not add
project include directories merely to simulate classic header architecture.
A documented public library/SDK header interface is a distinct exception
under MOD-015–030 and BLD-020: export its target-local build/install include
paths and qualify installed consumers. See
[`LIBRARY_AND_SDK_DESIGN.md`](LIBRARY_AND_SDK_DESIGN.md).

## Module ownership versus library artifacts (BLD-027–029)

A named C++ module owns declarations and definitions independently of its
linkable packaging. A module interface compiler output (BMI/CMI) is not a
static archive of object files. The [language rules for module units](https://eel.is/c++draft/module.unit)
do not require one library target for each named module or partition.
[CMake's CXX_MODULES file sets](https://cmake.org/cmake/help/latest/command/target_sources.html)
allow multiple distinct module interfaces to share one target. The compiler
still scans and compiles their translation units individually.

For example, a cohesive reusable framework can expose several named modules
but produce a single static library; its private implementation modules may
remain private to the target:

```cmake
add_library(project_framework STATIC)
add_library(Project::Framework ALIAS project_framework)
target_compile_features(project_framework PUBLIC cxx_std_26)
target_sources(project_framework
    PUBLIC FILE_SET CXX_MODULES
        FILES src/core/error.cppm src/core/url.cppm
              src/framework/render.cppm
    PRIVATE FILE_SET internal_modules TYPE CXX_MODULES
        FILES src/framework/render_detail.cppm
    PRIVATE
        src/core/error.cpp src/core/url.cpp
        src/framework/render.cpp src/framework/render_detail.cpp
)
set_property(TARGET project_framework PROPERTY CXX_SCAN_FOR_MODULES ON)

add_executable(project_app apps/project/main.cpp)
target_compile_features(project_app PRIVATE cxx_std_26)
target_link_libraries(project_app PRIVATE Project::Framework)
set_property(TARGET project_app PROPERTY CXX_SCAN_FOR_MODULES ON)
```

The names are illustrative, not required project directories or a universal
two-target topology. The framework's published interfaces must not import
private modules in a way that prevents consumers building them. Keep actual
external dependencies target-local. A separate library is justified when an
actual independently reusable or deployable surface, platform/backend choice,
ABI/configuration, or measured requirement demands it. A separate executable
or runtime-loaded plugin remains a product boundary, not a source module.
App-private modules can belong directly to the executable; independent test
consumers may justify a shared library. Do not force all sources into a giant
archive if that introduces unrelated dependencies or breaks visibility.

Inspect the generated compile and link graph, not only the directory of
archives. Consolidation reduces the number of archive/index operations but
does not mechanically reduce the number of compilation units or generated
BMIs; changing an object may require rebuilding a larger archive. A static
linker selects required object members; the aggregate archive size is not
the executable size. Keep object granularity and verify actual symbol
closure and dead-code elimination. See [Apple's linker explanation](https://developer.apple.com/videos/play/wwdc2022/110362/)
and [GNU linker options](https://sourceware.org/binutils/docs/ld/Options.html).
Use separate reproducible before/after build trees and report the BLD-029
metrics, treating size and timing as measurements rather than guarantees.

## Header ownership, dependency targets and IDE integration

Apply BLD-021–023. Register only actual headers (including import-based
compatibility headers) with their owning target, for example:

```cmake
target_sources(project_core PUBLIC
    FILE_SET public_headers TYPE HEADERS
    BASE_DIRS include
    FILES include/project/client.hpp
)
```

Install/export this set with the target using GNUInstallDirs. Keep private
headers private. Do not create include/ when no headers are required.
Use documented package targets, e.g. `find_package(Boost CONFIG REQUIRED
COMPONENTS json)` and `target_link_libraries(project_core PRIVATE Boost::json)`.
Apply the same dependency target to tools that use it. Under BLD-024–026,
select explicitly among a compatible installed package, upstream source
integration and a package manager. Source integration is a first-class
choice, not a silent fallback: use the upstream implementation entry point
in a dedicated target with the active compiler/STL/ABI and compile it once
per compatible configuration. For Boost.JSON, installed upstream headers
can supply boost/json/src.hpp in one isolated dependency translation unit;
link its objects or library without also linking a conflicting Boost::json
binary. Verify static link closure, license obligations, exported dependencies
and symbol conflicts. No mandatory downloads or package manager for this
mode. For compiled packages, use an executable compile/link probe exercising
real non-inline symbols, not just a header probe. See VER-021.
CMake may generate `@synth_` targets for unique module usage requirements;
these are not user-defined targets. Inspect the actual graph and kit/cache;
do not disable scanning or edit generated files to tidy the IDE. Supported
IDE filters or source groups are optional presentation aids, not guarantees.
See [target_sources](https://cmake.org/cmake/help/latest/command/target_sources.html),
[CMake modules](https://cmake.org/cmake/help/latest/manual/cmake-cxxmodules.7.html)
and [Boost.JSON](https://www.boost.org/latest/libs/json/doc/html/index.html).

Avoid global `CMAKE_CXX_FLAGS`, directory-wide include paths, or broad compile
definitions unless they are truly toolchain-wide and documented.

## Qt Quick Targets

For Qt Quick targets:

- use `find_package` with only required Qt components;
- register QML through `qt_add_qml_module`;
- guard QTP0004 before QML module registration;
- link target-local `Qt6::Quick`, `Qt6::Qml`, and Qt Quick Controls dependencies;
- add every nested directory containing a project-owned `QML_ELEMENT` header to
  the QML target with `target_include_directories`;
- copy `cmake/AimcppProjectChecks.cmake` and run
  `aimcpp_reject_final_qml_creatable_types` on every project-owned QML
  registration header before QML module registration;
- when controls replace visual delegates, define one customizable Qt Quick
  Controls style and select it in the composition root before QML loads;
- use the same minimum Qt version and effective Controls style for the
  application, strict QML lint, interaction tests, screenshots, and packaging;
- provide a strict `qmllint` target with zero project warnings and a
  warning-fatal runtime interaction test.
- list QML files with source-relative paths and assign deterministic
  `QT_RESOURCE_ALIAS` values before module registration, removing the
  architectural `ui/` prefix while retaining logical subdirectories;
- configure a project-wide `QT_QML_OUTPUT_DIRECTORY` for module artifacts and a
  target-local `RUNTIME_OUTPUT_DIRECTORY` for each executable so a target and
  URI with the same approved name cannot collide;
- make strict lint import the configured QML output root and use only command
  options supported by the declared minimum Qt version.

Qt's generated type registration source may include a MOC adapter by basename.
If `src/presentation/app_view_model.hpp` is not on the target include path, the
generated source can discover the type metadata but still fail to compile with
an undeclared class name.

```cmake
target_include_directories(MyApp
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src/presentation"
)
```

Do not move the adapter to the repository root and do not edit generated
`*_qmltyperegistrations.cpp` files.

The final verification configuration must leave every requested product option
enabled and build the default `all` target. Building only a core library or test
target does not exercise Qt-generated MOC, registration, resource, and QML cache
sources and cannot validate the graphical application.

### QML Resource Identity And Output Identity

Source layout, resource layout, and generated output layout are related but
serve different responsibilities:

```text
ui/Main.qml                              source boundary
:/qt/qml/MyApp/Main.qml                 resource identity
<build>/qml/MyApp/qmldir                generated module metadata
<build>/bin/MyApp[.exe]                 runtime target
```

Set `QT_RESOURCE_ALIAS` before `qt_add_qml_module`; removing an absolute path
alone does not define the desired resource identity. The root alias must agree
with `loadFromModule`, and aliases for nested files must preserve their logical
module directories.

Qt derives a default QML output directory from the URI. For an executable
backing target, a URI root equal to the target name can otherwise create a
directory at the exact path where a non-bundle executable must be linked.
Separate `qml/` and `bin/` roots instead of changing the approved target or URI.
The linker reaching this collision after MOC, RCC, cache generation, and C++
compilation is still a failed full build.

For the declared Qt 6.6 minimum, `qmllint` supports `--bare`, `-I`, and module
mode (`-M`). `--max-warnings` is available only from Qt 6.8, so generated CMake
must add it conditionally while retaining the zero-warning gate on Qt 6.6/6.7.

The copy-ready implementation is in `PROJECT_CMAKE_BASELINE.md`. Its style
compile definition, `QQuickStyle::setStyle` ordering, strict lint target, and
warning-fatal smoke environment form one contract. Do not remove one piece and
fall back to the workstation's native style. The smoke executable must
understand `--smoke-test`, reach explicit readiness, and exercise primary-path
lazy QML; a fixed timer is not sufficient evidence.

## Configure Failure Workflow

Collect evidence before editing:

```bash
cmake --version
ninja --version
c++ --version
```

Then inspect:

```text
CMAKE_VERSION
CMAKE_GENERATOR
CMAKE_CXX_COMPILER_ID
CMAKE_CXX_COMPILER_VERSION
CMAKE_CXX_STANDARD
CXX_SCAN_FOR_MODULES
```

If configure fails, stop. Do not run build and tests and then report missing
`build.ninja` or zero tests as additional root causes.

## Legacy Import-Std Projects

When migrating legacy experimental import-std configurations:

1. Remove the UUID gate and the obsolete pre-4.5 import-std capability and
   `CXX_MODULE_STD` toggles.
2. Preserve application-owned `.cppm` modules and the selected project profile.
3. Use `import std;` for a CMake 4.5+ build only
   after qualifying the exact compiler, STL, SDK, target and Ninja tuple with
   the standalone probe. Treat the metadata-path override as optional.
4. Recreate the build directory to eliminate stale experimental cache state.

Do not incorrectly remove a valid CMake 4.5 metadata override from a
verified import-std project.

## Linux

GCC 15, CMake 3.30/3.31, and Ninja can build project-owned modules with standard
headers. No repository-local CMake bootstrap or libstdc++ module metadata repair
is required. Fedora and Ubuntu verification should use their packaged CMake and
the same `scripts/verify-linux.sh` path.

Do not infer support from version numbers alone. Each compiler/CMake/generator
combination must still pass configure, build, and tests.
