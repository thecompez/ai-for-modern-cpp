# Public Library And SDK Design

Canonical: MOD-015–024, BLD-020, VER-019; also MOD-001–014, FEAT-025.

## Select the consumer contract

An application, engine or internal service defaults to project-owned modules.
A distributable C++ library, SDK or framework may need a textual public
interface even when its internal architecture is module-first. Evaluate the
supported consumer toolchains, build systems, templates, embedding requirements,
distribution channels, ABI expectations and maintenance costs before choosing:

| Mode | Appropriate when |
|---|---|
| Module-only | All supported consumers can build the public modules |
| Module-first with public headers | Supported consumers need textual integration, public templates or a stable compatibility boundary |
| Existing header-first or header-only | Existing contract or explicit approved constraints require it; do not extend it into unrelated internal production code |

Record the choice and the supported C++ language revision, compiler/STL,
platforms and package variants. A header interface can require C++26; supporting
headers does not automatically support C++17/20/23. Do not offer both modes
merely to satisfy a directory convention.

## Suggested layout

```text
include/
  library/
    client.hpp        # intentional textual public API, if selected
src/
  library.cppm        # public module entry point, if selected
  core/
    client.cppm       # internal module interface
    client.cpp        # implementation
cmake/
tests/
  consumers/
    headers/
    modules/
    mixed/            # only if mixed consumption is supported
```

Install only the intentional public surface. A private module interface is
not automatically a public API. A public template may legitimately require
reachable definitions; do not move it out of line merely for layout.

## Ownership and interoperability

Choose a single canonical contract and establish attachment for each entity.
A declaration attached to a named module is not made equivalent to a global
module declaration by matching its spelling or generating it from the same
schema. Never create a second definition or redeclare named-module-owned
entities in textual headers. Namespaces do not establish module ownership.

Viable designs include a canonical global-module public compatibility API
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

References: [module.unit](https://eel.is/c++draft/module.unit),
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
