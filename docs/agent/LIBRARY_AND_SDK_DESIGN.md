# Public Library And SDK Design

Canonical: MOD-015–030, BLD-020–029, VER-019–021; also MOD-001–014, FEAT-025.

## Select the consumer contract

An application, engine or internal service defaults to project-owned modules.
A distributable C++ library, SDK or framework may need a textual public
interface even when its internal architecture is module-first. Evaluate the
supported consumer toolchains, build systems, templates, embedding requirements,
distribution channels, ABI expectations and maintenance costs before choosing:

| Mode | Appropriate when |
|---|---|
| Native modules only (default) | All supported consumers can build the public modules |
| Native modules + import-based headers | Module-capable consumers need include syntax; no independent textual support promised |
| Native modules + independent textual adapter | Consumers cannot import modules; explicitly define adapter type/ABI and integration contract |
| Global-module public API + qualified module facade | Existing public type identity, ABI or consumer constraints justify global attachment |
| Existing header-first or header-only | Existing contract or explicit approved constraints require it; do not extend it into unrelated internal production code |

Record the choice and the supported C++ language revision, compiler/STL,
platforms and package variants. A header interface can require C++26; supporting
headers does not automatically support C++17/20/23. Do not offer both modes
merely to satisfy a directory convention.

Prefer native ownership for new SDKs; preserve established API/ABI unless a
migration is approved. An import-based header is an optional convenience, not
a second implementation, a header unit, or a solution for a module-incapable
build system. Evaluate actual consumers before adding any compatibility layer.

## Suggested layout

For a single-library repository, prefer a shallow responsibility-based source
layout. The library-name directory under `include/` is a public include-path
prefix that avoids collisions in a shared installation; it is not a reason to
repeat that directory under `src/`. Use a project-name source subtree only when
it communicates an actual component boundary. These paths are examples, not
an ISO requirement or a mandate to reorganize an existing working project.

```text
include/
  library/
    client.hpp        # optional import-based header OR independent adapter API
src/
  library.cppm        # public module entry point, if selected
  core/
    client.cppm       # owning named module interface
    client.cpp        # implementation of that same module
adapters/
  textual/            # only if an independent textual API is required
cmake/
tests/
  consumers/
    headers/
    modules/
    mixed/            # only if mixed consumption is supported
```

A root entry module may re-export the existing public owning module without
moving its declarations or changing established import names. Keep existing
module names and include paths when reorganizing files unless a reviewed
compatibility migration explicitly changes them. Requalify CMake source sets,
installed public closure and independent consumers after moving module units.

Install only the intentional public surface. A private module interface is
not automatically a public API. A public template may legitimately require
reachable definitions; do not move it out of line merely for layout.

## Ownership and interoperability

Choose a single canonical contract and establish attachment for each entity.
A declaration attached to a named module is not made equivalent to a global
module declaration by matching its spelling or generating it from the same
schema. Never create a second definition or redeclare named-module-owned
entities in textual headers. Namespaces do not establish module ownership.

Prefer native named-module-owned public types for new projects. Other viable
designs include a canonical global-module public compatibility API
exposed through a standards-conforming, toolchain-qualified module facade,
or separate module and textual adapter types forwarding to shared internal
behavior (possibly through a versioned C ABI). The latter must not promise
type identity or unrestricted mixing. Another option is separate, explicitly
incompatible package variants built from a single contract and shared behavior.
Do not assume a header-unit import, export-using pattern or compiler extension
works on all supported toolchains. Prove exact declaration attachment,
reachability, linkage and type identity where promised; otherwise restrict the
mode or reject unsupported combinations. Do not use a successful link as
proof against ODR violations requiring no diagnostic.

Keep shared behavior in the owning implementation. Deterministic generation
of surface declarations, schemas or adapters is optional; inspect generated
ownership and test drift rather than treating generation as proof of parity.

## Native module example (language pattern, not a qualified package)

`src/core/client.cppm`:

```cpp
export module library.core.client;

export namespace library::core {

class Client
{
public:
    [[nodiscard]] auto version() const noexcept -> int;
};

}
```

`src/core/client.cpp`:

```cpp
module library.core.client;

namespace library::core {

auto Client::version() const noexcept -> int
{
    return 1;
}

}
```

`src/library.cppm`:

```cpp
export module library;

export import library.core.client;
```

Optional `include/library/client.hpp`:

```cpp
#ifndef LIBRARY_CLIENT_HPP
#define LIBRARY_CLIENT_HPP

import library.core.client;

#endif
```

The non-partition implementation unit implicitly imports its primary interface.
The optional header is included at global namespace scope; in a module unit
its import must obey the applicable import placement rules. It requires the
same module-capable compiler and dependency discovery as direct import. Install
and export the full required public module dependency closure, not just the
facade. Propagate the required language level through target compile features
(e.g. `target_compile_features(library PUBLIC cxx_std_26)` for a C++26 API);
setting only the producer's `CXX_STANDARD` is not a consumer contract. If the scanner cannot discover the header's import, the convenience
mode is not qualified; do not fake support via duplicate class declarations.

An independently textual consumer instead needs a distinct adapter contract
(e.g. an opaque C ABI handle plus a C++ RAII wrapper) or a qualified
Global Module design. Do not promise identical C++ types across distinct
adapters. PImpl alone does not change declaration attachment.

## Implementation Hiding (MDL-007)

Prefer direct or module-private value composition for ordinary internal types.
A named private type clarifies ownership but does not hide representation if
it is stored by value in a published class; a C++ module can hide names from
source consumers without guaranteeing stable layout or ABI. Introduce PImpl
only when justified by binary compatibility, dependency isolation or a
compilation boundary. Account for allocation, indirection, cache behavior,
exception guarantees and ownership. A C-compatible opaque handle can better
fit a cross-toolchain boundary; specify creator/destroyer, versioning and
error handling explicitly.

For exclusive dynamic lifetime use `std::unique_ptr<Impl>` when appropriate.
Define the destructor and other operations that may delete an incomplete
implementation out of line where it is complete. Define moves only if the
moved-from state and lifecycle are valid. The
[native consumer fixture](../../tests/fixtures/class_design/counter.hpp)
checks header-only consumption of the declaration plus linkage to its hidden
implementation; it is not binary-compatibility certification across versions
or toolchains. See [unique_ptr destruction](https://eel.is/c++draft/unique.ptr.single.dtor).

## Choose artifact boundaries separately from named modules

Apply BLD-027–029. A library can publish a facade and multiple named module
interfaces from one artifact while keeping other module interfaces private.
Library, SDK, platform variant and independently deployable extension
boundaries follow real consumer and packaging requirements, not a count of
classes, named modules or source files. Preserve internal translation units,
ABI and ownership when regrouping targets; verify installed consumers and
symbol closure. An application-only module need not be a separately linkable
library. See [target and artifact topology](CMAKE_AND_TOOLCHAINS.md).

## Keep compatibility at the boundary

For a canonical global-module API, centralize textual inclusion in a cohesive
bridge and import that bridge from internal named modules. A separately built
public facade may also include the canonical header when consumer packaging
requires it; an ordinary implementation unit defining global-module public
members may need the header as well. Document these distinct boundaries.
Do not repeat the public SDK header in every protocol, transport or resource
module. Keep new internal types and algorithms owned by their named modules.
If public types do not need shared identity, evaluate native module ownership
with explicit adapter types rather than copying definitions across attachments.
Do not change an existing ABI or remove a qualified consumer mode solely to
reduce includes. Inspect actual dependency edges and record any necessary
compiler-specific exceptions; measure comparable builds before performance
claims. Standard/third-party includes in global module fragments are not
project-owned textual API dependencies.

Design rationale: Richard Smith's [P1103R3](https://wg21.link/P1103R3),
section 2.3.4, explicitly describes bottom-up modularization. The C++23
standard-library modules paper [P2465R3](https://wg21.link/P2465R3) and
[std.modules](https://eel.is/c++draft/std.modules) specify identity across
standard-library access modes, while leaving attachment unspecified; this
library-specific guarantee is not automatically extended to user SDKs.
Native-first is our engineering preference, not an ISO mandate.

References: [module.import](https://eel.is/c++draft/module.import), [module.unit](https://eel.is/c++draft/module.unit),
[basic.def.odr](https://eel.is/c++draft/basic.def.odr),
[Clang standard modules guidance](https://clang.llvm.org/docs/StandardCPlusPlusModules.html#reduce-duplications).
The working draft defines language semantics; compiler documentation supplies
implementation guidance, not a universal normative architecture rule.

## Public interface and package

- Use self-contained public headers with direct dependencies, include guards
  or an equivalent qualified mechanism, minimal macros, documented ownership,
  lifetimes, error semantics and thread-safety contracts.
- Keep private dependencies private; declare required transitive dependencies,
  target language level, visibility and static/shared export conventions.
  Do not promise STL layouts or C++ ABI across incompatible compilers.
- Export relocatable CMake targets with build/install include paths where
  needed, versioned package configuration and dependency discovery. Install
  public module interface sources and appropriate module metadata when
  supported; BMIs are compiler/version/configuration-specific artifacts.
  Rebuild them for the consumer where qualified.
- Document import and include entry points, supported combinations, versioning,
  deprecation and migration. Use independent target/package variants when
  ownership or compiler constraints make mixing invalid.
- Consider Conan/vcpkg only where the distribution plan calls for them;
  validate recipes and package consumers before making support claims.

Register actual public headers as a `HEADERS` file set under BLD-021. Use
qualified upstream dependency targets under BLD-022; keep synthetic CMake
targets untouched (BLD-023). Apply source metadata and Doxygen contracts
at canonical declarations (SYN-031–032, VER-020). See
[CMake guidance](CMAKE_AND_TOOLCHAINS.md) and [source layout](SOURCE_LAYOUT.md).

## Acceptance

For each advertised configuration, use a clean independent consumer project
against the installed package (not source-tree include paths). Compile each
public header alone, import each promised module, compile/link/run representative
positive and error cases, verify the same observable contract, and exercise
static/shared linkage if both are promised. If mixing is supported, include
distinct header/import translation units linked into the same program and
test cross-boundary values and ownership as applicable; also review ODR and
ABI independently of linking. Verify package relocation and dependency
discovery. Negative checks should reject unsupported modes or configurations
with a useful diagnostic. Record exact compiler/STL, flags, commands and results.

## Example decision (documentation, not an executable proof)

A C++26 cloud SDK must support native consumers whose build systems do not
scan modules. Retain `include/library/client.hpp` as a justified public
boundary, use modules for internal HTTP/resource behavior, and publish
`import library;` only after qualifying its adapter/ownership model. Do not
copy a module-owned Client definition into the header; do not infer older
language or cross-compiler ABI support. If same-program mixing cannot be
qualified, document and enforce mutually exclusive consumption modes.
