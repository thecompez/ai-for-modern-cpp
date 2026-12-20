# Qualifying `import std;` with CMake 4.5+

CMake 4.5 made standard-library module integration non-experimental. It removed
the `CMAKE_EXPERIMENTAL_CXX_IMPORT_STD` gate and the former
`CMAKE_CXX_COMPILER_IMPORT_STD`, `CMAKE_CXX_MODULE_STD`, and target
`CXX_MODULE_STD` setup. Do not carry those settings into 4.5. Project-owned
named modules remain a separate requirement. See the
[CMake 4.5 release notes](https://cmake.org/cmake/help/v4.5/release/4.5.html)
and the [CMake module manual](https://cmake.org/cmake/help/v4.5/manual/cmake-cxxmodules.7.html).

## Choose one verified source path

Start new projects from the [C++26 import-first starter](../../examples/import-std-starter/README.md).
Treat C++26 mode, `import std;`, reflection, and each new library facility
as separate acceptance checks; see the [platform matrix](CXX26_PLATFORM_QUALIFICATION.md).
Qualify every claimed target tuple; do not migrate an existing project just
because a CMake release supports the feature. The historical repository proof
retains its minimal owning headers. A required unverified target remains
unverified; if imports are blocked, agree on a compatibility profile before
using headers instead. Never silently toggle modes or replace project modules.

- Normal declaration lookup: use `import std;` and remove redundant standard
  headers. Do not use it as justification to import unrelated dependencies.
- `import std.compat;`: private adapter use only, when global C names such as
  `::strlen` are necessary. Ordinary C++ consumers should use `std::strlen`
  through `std`; do not import both to obtain the same declarations.
- Macros are not exported: textually include their owning headers, for example
  `<cassert>` for `assert` or `<version>` for library feature-test macros.
  In an ordinary translation unit, put these includes before the imports for
  the measured GCC/libstdc++ tuple. In a named module unit, put required
  textual includes in the global module fragment before the named declaration.
- Keep third-party textual headers in that same narrow global fragment or in a
  non-module adapter. In module purview, put normal imports after the named
  declaration and before owned declarations. Do not invent a global fragment
  for an import-only unit. Test any package-sensitive header/include ordering
  and avoid re-exporting compatibility bindings from application APIs.

## Native discovery and evidence

```cmake
cmake_minimum_required(VERSION 4.5)
project(std_module_probe LANGUAGES CXX)
add_executable(std_module_probe main.cpp)
target_compile_features(std_module_probe PRIVATE cxx_std_23)
set_property(TARGET std_module_probe PROPERTY CXX_SCAN_FOR_MODULES ON)
```

Select Ninja or Ninja Multi-Config. Supply
`CMAKE_CXX_STDLIB_MODULES_JSON` only if a genuinely installed, valid manifest
matching the selected compiler/STL/sysroot exists and native discovery misses
it. Do not generate a replacement manifest, rewrite a vendor manifest, copy
in another toolchain's module source, or enable a legacy gate to bypass a
failure. Ubuntu before 26.04 is listed by CMake as having broken packaged
libstdc++ manifests; verify actual packaging before diagnosing a compiler defect.

Run the [standalone probe](../../examples/stdlib-modules/README.md): qualify
both language modes as required, compiler dependencies and automatic BMIs,
a clean build, parallel build, incremental build and runtime on the actual
target. Inspect failures before choosing the documented header path. Keep
separate build trees across compiler versions, STL builds, target triples,
architectures, SDK/deployment versions, configurations and significant
preprocessor, ABI or language options. Treat BMIs as toolchain-specific
build products, not portable inputs or published SDK artifacts.

See the [qualification matrix](STDLIB_MODULE_QUALIFICATION.md) for actual
evidence, upstream limitations, and benchmark reproduction. This guide does
not qualify any downstream project by reference alone.

## WebAssembly version floor

For new **standalone WebAssembly import-first** targets, use Emscripten
**7.0.5 or newer** as the project floor. 7.0.5 is the first release verified
by this repository for this path, not a claim that older 7.x is broken or
that every newer release works. Use the SDK's own target manifest if native
discovery misses it. Require a clean build and the intended runtime test
(browser or Node) on every newly selected toolchain; C++26 library facilities
are a separate gate.

This floor does not authorize switching a prebuilt Qt WebAssembly SDK to
another Emscripten version. Match the Qt binary's documented SDK; if it is
below this floor, prefer a separately qualified Qt/Emscripten pair for imports
or explicitly choose the header compatibility profile for that build. Do not
combine a Qt binary built with Emscripten 5.0.5 with Emscripten 7.0.5.

## Qt Quick boundary

Keep Qt 6.12 meta-object and QML registration in conventional Qt C++
headers/sources while the pure C++ core uses the standard module. Qualification
of a console target is not evidence for Qt. Run the [Qt Quick boundary
probe](../../examples/qt-import-std/README.md), including generated moc/QML,
a runtime property check, and QML lint. A Qt WebAssembly binary SDK must be
paired with its documented Emscripten version. Direct AUTOMOC of a C++ module
interface is a separate path requiring Qt 6.13 or newer according to the
[CMake 4.5 release notes](https://cmake.org/cmake/help/v4.5/release/4.5.html#autogen).
