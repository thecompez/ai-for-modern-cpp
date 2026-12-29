# AI for Modern C++ — Project Conformance Kit

This kit installs the pinned source-layout formatter and native source audit into
an existing C++ repository. It does not download dependencies during the
consumer project's configure step.

## Export

From a checkout of AI for Modern C++ at the exact revision you intend to pin:

```sh
cmake \
  -DAIMCPP_SOURCE_DIR="$PWD" \
  -DAIMCPP_AUTHORITY_COMMIT="$(git rev-parse HEAD)" \
  -DDESTINATION=/absolute/path/to/consumer-project \
  -P scripts/export-project-conformance-kit.cmake
```

The exporter refuses to overwrite existing files unless
`-DAIMCPP_OVERWRITE=ON` is explicitly supplied. Review every replacement.

## Consumer CMake integration

Set the project standard before creating targets, include CTest, then include
the kit and enable its configure-time contract and source-conformance target:

```cmake
cmake_minimum_required(VERSION 4.5)
project(ProjectName LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
include(cmake/AimcppConformance.cmake)
aimcpp_enable_project_conformance()

add_subdirectory(src)
```

Reusable libraries should still publish their minimum language requirement
with target-scoped `target_compile_features(... PUBLIC cxx_std_26)`. Module
targets must independently enable `CXX_SCAN_FOR_MODULES`.

## Local conformance check

```sh
cmake -S tools/source_audit -B build/aimcpp-source-audit -G Ninja
cmake --build build/aimcpp-source-audit
ctest --test-dir build/aimcpp-source-audit --output-on-failure --no-tests=error
cmake -DAUDIT=build/aimcpp-source-audit/aimcpp_source_audit \
  -DPROJECT_ROOT="$PWD" -P scripts/check-format.cmake
```

The gate runs the pinned clang-format 18 profile, formatter regression
fixtures, and native supplemental source audit. It checks tracked project-owned
C++ files by default. Pass explicit `-DSOURCES=...` paths when validating new
untracked files. Semantic review, build, tests, ABI, lifetime, toolchain and
platform qualification remain separate acceptance gates.

## Required CI check

The exported `.github/workflows/project-conformance.yml` runs the same native
audit and formatter gate on pushes and pull requests. Protect the target branch
by making the workflow's `C++ source conformance` job a required status check.
The exporter cannot change repository branch-protection settings.

## Authority and maintenance

`AUTHORITY.lock.json` records the exact policy revision used for this export.
Agents must load the pinned `AGENTS.md`, canonical policy families and
applicable guides from that revision before C++ changes. Re-export only after
reviewing and intentionally upgrading the authority revision.
