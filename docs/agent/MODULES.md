# C++ Module Decisions

Use this guide for module creation, interface changes, implementation movement,
or module-related review. Canonical rules: `MOD-*` and `BLD-*`.

## File Roles

| File | Allowed content |
|---|---|
| `.cppm` | Exported declarations, concepts, lightweight templates, small compile-time values |
| `.cpp` module implementation | Non-trivial algorithms, mutation, I/O, private behavior |
| `.cpp` executable | Composition, startup, top-level error translation |
| `.hpp` | Explicit third-party, ABI, C API, Qt MOC, or documented public library/SDK compatibility boundary (MOD-015–030) |
| `.h` | Forbidden unless required by an external ecosystem |

## Standard Library Policy

Project-owned C++ modules are required. New projects start with `import std;`
and qualify each target; the repository proof retains its historical headers.

- In header-based `.cppm` and implementation units, place only necessary
  standard headers in the global module fragment before the named declaration.
- Never write `import std;` in this repository's default header-based proof.
- Prefer `import std;` in a deliberately selected CMake 4.5+ build
  after qualifying the exact toolchain tuple. Keep required textual macro
  headers and third-party headers in global fragments, and restrict
  `std.compat` to intentional C-name interoperability. Consult
  [`IMPORT_STD_CMAKE45.md`](IMPORT_STD_CMAKE45.md).
- Do not introduce automatic header/import switching or duplicate source trees.
- Never replace project-owned `.cppm` modules with project headers.

The explicit headers compatibility path may retain CMake 3.30+;
CMake 4.5 availability alone does not qualify a compiler/stdlib tuple.

## Interface Test

Keep code in `.cppm` only when an importer must see it to compile or when the
implementation is genuinely trivial.

Move code to `.cpp` when it:

- performs I/O or mutation;
- contains a long algorithm;
- introduces platform branches;
- depends on private helpers;
- would cause unrelated importers to recompile frequently;
- exposes implementation choices rather than contract.

## Canonical Shape

Apply [NAMESPACE_USAGE.md](NAMESPACE_USAGE.md) (SYN-013) to ownership, imports,
interface and implementation lookup. Import does not introduce a namespace into
unqualified lookup. Apply [SOURCE_LAYOUT.md](SOURCE_LAYOUT.md) (SYN-024–SYN-030) to both interface
and implementation units: separate module sections and independent declarations;
keep attached documentation and template prefixes with their declaration.

```cpp
module;

#include <string>
#include <string_view>

export module project.identity;

export namespace project::identity {

/**
 * @brief Represents a validated user identifier.
 */
class UserId final
{
public:
    explicit UserId(std::string value);
    [[nodiscard]] std::string_view value() const noexcept;

private:
    std::string m_value;
};

}
```

```cpp
module;

#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

module project.identity;

namespace project::identity {

UserId::UserId(std::string value)
    : m_value(std::move(value))
{
    if (m_value.empty()) {
        throw std::invalid_argument{"User identifier must not be empty."};
    }
}

std::string_view UserId::value() const noexcept
{
    return m_value;
}

}
```

`module;` begins the global module fragment. Including a standard header after
`export module project.identity;` or `module project.identity;` would place its
declarations in the named module purview and is forbidden.

Ordinary non-module `.cpp` entry points include the minimal standard headers at
the top of the translation unit, then import project modules.

## CMake Registration

```cmake
target_sources(project_identity
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            src/project/identity.cppm
    PRIVATE
        src/project/identity.cpp
)

set_property(TARGET project_identity PROPERTY CXX_SCAN_FOR_MODULES ON)
```

The interface belongs in a `CXX_MODULES` file set. The implementation is a
normal private source. Consumers link the target and import the module.

## Declaration Ownership And Redeclaration (MOD-013 / MOD-014)

Import the canonical owning module rather than forward-declaring its entity
from another named module. A namespace is not a module ownership boundary.
The interface and its implementation/partitions must attach declarations
and definitions of the same named-module-owned entity to that module.
Check linkage, reachability, corresponding overloads, constraints, type and
ODR rules. Some cross-unit violations require no diagnostic.
See [LANGUAGE_AND_SYSTEM_BOUNDARIES.md](LANGUAGE_AND_SYSTEM_BOUNDARIES.md)
for worked examples and standard exceptions.

## Public library and SDK compatibility

For a distributable public interface, apply MOD-015–030 and
[`LIBRARY_AND_SDK_DESIGN.md`](LIBRARY_AND_SDK_DESIGN.md). A public header
boundary is not a replacement for internal modules. Do not duplicate a
named-module-owned entity in a header; explicitly design declaration
attachment and any adapter or re-export, and qualify each consumer mode.
Prefer imports of a cohesive compatibility bridge over repeated public SDK
header includes in internal module units. A facade exporting existing global
entities is not their declaration owner.

New APIs prefer native named-module attachment. A non-partition implementation
unit `module M;` implicitly imports its primary interface; a partition does
not inherit that rule. Optional guarded import-based headers refer to owning
public modules at global namespace scope and require qualified module scanning.
Independently textual headers are a different compatibility contract. See the
native example and standards references in the SDK guide.

## Re-exports And Facades

Directory hierarchy is independent of named-module identity. For a single SDK,
see the responsibility-based `src/` layout in `LIBRARY_AND_SDK_DESIGN.md`;
retain the public `include/<library>/` prefix and existing import names.

## Source Directory And File Naming

Apply NAM-013: use directories for stable architectural context and concise
lowercase `snake_case` filenames for local responsibilities. Do not repeat the
entire parent path in every basename, and do not add arbitrary one-file
subdirectories. For example:

```text
src/platform/storage/sqlite/workspace/
  store.cppm
  store.cpp
  schema.cpp
  transactions.cpp
```

Do not name the files `workspace_store.cppm` and
`workspace_store.cpp`: the parent directory already carries the
`workspace` context. Keep the basename focused on the local responsibility.
The interface and implementation can both belong to
`leap.platform.storage.sqlite_workspace`; the path does not impose that module
identity. Multiple `.cpp` implementation units may attach to the same named
module with `module leap.platform.storage.sqlite_workspace;`. A true module
partition is declared in source with a colon, for example
`module leap.platform.storage.sqlite_workspace:schema;`. A directory or a
filename suffix never creates a partition. Do not introduce partitions merely
to shorten filenames or split a small implementation; use them only for a
cohesive internal module boundary. Keep module identity, source path, and
partition identity as three separate design decisions.

A facade module may re-export cohesive public modules when it provides a stable
entry point. Do not create a facade merely to hide unclear dependency design.

## Review Questions

1. Does the module own one recognizable responsibility?
2. Can an importer understand the public contract without the implementation?
3. Are heavyweight operations outside the interface?
4. Are standard headers in the global module fragment?
5. Does the new project use the import-first starter, with evidence for every claimed target and any compatibility profile documented?
6. Does the namespace mirror the dotted module identity?
7. Is the interface registered in the CMake module file set?
8. Do tests consume the public module instead of implementation files?
