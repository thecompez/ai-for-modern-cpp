# Canonical Policy — Architecture

## 6. Architecture Rules

- **ARC-001** — Each behavior MUST have a clear owning subsystem.
- **ARC-002** — Dependencies SHOULD point from composition and adapters toward
  stable domain abstractions, not the reverse.
- **ARC-003** — Public interfaces MUST expose the smallest useful surface.
- **ARC-004** — Platform code, third-party adaptation, and low-level operations
  MUST remain at explicit boundaries.
- **ARC-005** — Vague dumping grounds such as `utils`, `helpers`, `common`, and
  `misc` MUST NOT be introduced without an existing domain-specific reason.
- **ARC-006** — New abstractions MUST solve a demonstrated design pressure; do
  not add speculative layers.
- **ARC-007** — Repository layout MUST communicate responsibility. New
  user-facing applications SHOULD separate domain, application, presentation,
  adapter, composition, and UI assets when those responsibilities exist; empty
  ceremonial layers and technology-named dumping grounds are forbidden.
  Directory hierarchy SHOULD carry stable layer/domain/subdomain context, while
  filenames SHOULD identify local responsibility instead of redundantly
  repeating the full parent path. Create subdirectories for cohesive groups or
  meaningful boundaries, not one-file wrappers or arbitrary depth. Keep paths
  as shallow as the architecture permits; add filename context only when it
  resolves sibling ambiguity or improves necessary standalone discovery.
  When a directory already names a domain, do not repeat that domain in every
  child basename (for example, `workspace/store.cppm`, not
  `workspace/workspace_store.cppm`). Physical directory structure does not
  define C++ module or partition identity.

- **ARC-008** — Before adding or changing a reusable rule, validation policy,
  arithmetic operation, identity/value contract or cross-cutting mechanism,
  agents MUST search existing owners and consumers for semantic equivalents.
  One rule MUST have one canonical implementation at the narrowest stable
  owner; consume it instead of copying it. Share primitives and compose
  explicitly distinct policies rather than merging superficially similar
  semantics. Do not create a generic dumping ground or erase necessary
  domain boundaries. Apply CST-007–009 to constants and limits. Independent trust-boundary enforcement (including
  database constraints) remains mandatory where applicable; test semantic
  parity rather than treating defense in depth as redundant duplication.

See `docs/agent/ARCHITECTURE.md`.

---

## 6A. Persistence And Database Rules

Apply these rules whenever a task introduces or changes persistent storage.
Do not introduce a database, ORM, metadata engine, or generic abstraction without
an actual persistence requirement and evidence of its suitability.

- **DB-001** — Externalize connection target, driver, credentials and physical
  namespace selection into explicit trusted deployment configuration. Never
  scatter database or schema names in executable domain or repository code.
  Credentials and privileged migration identities must remain separate.
- **DB-002** — Keep stable logical entities and fields distinct from physical
  names. One versioned data dictionary/mapping and explicit naming convention
  own physical identifiers. Validate completeness, uniqueness, length and
  compatibility; configuration alone must never rename existing data.
- **DB-003** — Domain/application contracts are persistence-ignorant; adapters
  and data mappers own SQL, serialization and engine-specific behavior.
- **DB-004** — Prefer constrained typed mappings and query composition when
  actual consumers share the contract. Preserve complex native SQL when useful;
  do not build an ORM or decorative concept by default.
- **DB-005** — Bind values with the engine's parameter API. SQL identifiers
  cannot be value-bound: resolve only trusted logical IDs and use correct
  engine escaping or a stricter validated alphabet plus quoting. Never
  interpolate untrusted fragments or perform blind SQL string replacement.
- **DB-006** — Reuse canonical mapping and repository/unit-of-work mechanisms.
  Keep physical details out of callers and do not duplicate business rules.
- **DB-007** — Version migrations and independently qualify constraints,
  triggers, functions, indexes, references and naming-sensitive dispatch.
  Never rewrite applied migrations; changes to physical layout need a reviewed,
  versioned migration or fresh installation. Fail on stale or incompatible maps.
- **DB-008** — Preserve atomicity, transaction isolation, durable replay,
  rollback and unknown-commit semantics across persistence refactors. Apply
  CST-004/005/009: no unsupported lifetime caps in SQL, C++ or persisted
  contracts; preserve independent integrity and complete, scoped retrieval.
- **DB-009** — Check the actual connected target and privileges before mutation.
  Qualification must use an explicitly isolated database/role; configurable
  names must not weaken production safety. Restrict search paths and privileges.
- **DB-010** — Verify alternate layouts with real integration tests, invalid
  configuration and identifier injection rejection, migration history and
  affected transaction regressions. Disclose untested engines and deployment
  paths. Lexical guards alone are not proof of persistence correctness.

See `docs/agent/PERSISTENCE.md`.

## 7. Language And Module Rules

This repository targets C++20 or newer and uses C++26 for its executable
reference path. Prefer C++26, then C++23, with C++20 as the minimum family for
derived repositories.

- **MOD-001** — New internal production code MUST use C++ modules by default.
- **MOD-002** — Named-module-owned exported declarations MUST live in `.cppm`
  files. Explicit public compatibility boundaries follow MOD-015–030.
- **MOD-003** — Non-trivial implementations MUST live in `.cpp` implementation
  units.
- **MOD-004** — Large algorithms, filesystem mutation, networking, database
  logic, UI behavior, and platform branches MUST NOT live in exported module
  interfaces.
- **MOD-005** — Lightweight templates, concepts, compile-time constants, small
  value types, and small `constexpr` functions MAY remain in `.cppm` when
  visibility is required.
- **MOD-006** — New `.h` files are forbidden unless an external tool or ABI
  requires that exact extension.
- **MOD-007** — `.hpp` is reserved for third-party, ABI, C API, or textual
  compatibility boundaries, including approved public library/SDK interfaces
  and import-based headers under MOD-015–030; it is not the default internal
  project architecture.
- **MOD-008** — Any header boundary MUST be isolated, documented, and kept out
  of domain logic.
- **MOD-009** — Project-owned internal production boundaries MUST use C++
  modules. Standard-library integration MUST NOT cause a fallback to project
  headers or classic header/source architecture. A public compatibility
  interface is a distinct, explicitly selected boundary under MOD-015–030.
- **MOD-010** — Prefer `import std;` for standard-library declarations on fully
  qualified, explicitly selected toolchains (BLD-005 and BLD-010). Do not
  duplicate the same declarations with redundant textual headers. Reserve
  `import std.compat;` for a narrow adapter that needs the standardized global
  C names; do not re-export it from a product interface. It does not supply
  macros. Newly generated projects start with the import-first baseline; a
  documented compatibility profile may retain minimal owning standard headers
  when an unsupported target requires it. This repository's historical proof
  is not a new-project template. Existing projects MUST NOT migrate implicitly; see
  `docs/agent/IMPORT_STD_CMAKE45.md`. Project-owned `.cppm` modules remain mandatory.
- **MOD-011** — A module unit MUST put required textual headers, including
  macro-owning headers and third-party headers that cannot be imported, in
  the global module fragment after `module;` and before its named declaration.
  Normal imports follow the named declaration, before owned declarations or
  definitions; do not put imports in the global fragment. Omit an unused
  global fragment. Keep third-party macro/include boundaries narrow and verify
  header/import order with the selected toolchain. Do not include standard-
  library headers in the named-module purview.
- **MOD-012** — Standard-library headers do not authorize new project-owned
  `.h` or `.hpp` files. Standard headers and project headers are distinct
  architectural concerns.
- **MOD-013** — Every project-owned entity MUST have one canonical
  declaration owner. Reuse the owning module's declaration by import;
  do not redeclare or forward-declare an entity owned by a different
  named module. Definitions MUST attach to the same module as their
  declarations, subject to the standard's exact attachment exceptions.
  Namespaces do not establish module ownership.
- **MOD-014** — Multiple declarations of one entity MUST agree in type,
  constraints, exception specification and other required properties.
  Respect scope, linkage, reachability, overload and ODR rules; an alias
  of a parameter type does not create a new overload. Do not rely on
  a successful link to rule out ill-formed-no-diagnostic-required cases.
  Review cross-unit declarations and verify importers on supported targets.
- **MOD-015** — Public libraries, SDKs and frameworks SHOULD evaluate consumer
  requirements before selecting native modules alone, native modules with
  import-based headers, or a qualified textual compatibility interface.
  `.hpp` files under `include/<library>/` MAY provide a supported public
  compatibility interface when justified by consumer toolchains, build
  integration, templates or interoperability. Record the chosen surface,
  language minimum, supported toolchains and rationale. Do not introduce
  headers into unrelated internal modules or require dual interfaces without need.
- **MOD-016** — Dual interfaces MUST have one canonical public contract and
  one owner per C++ entity. Never copy a named-module-owned declaration into
  a global-module header, or assume identical spelling or generated source
  establishes identity. Choose an explicit, standards-conforming bridge or
  separately documented adapter types; preserve ODR, linkage, lifetime and
  ABI. Shared implementation MUST NOT be duplicated; any necessary inline
  templates or definitions must follow the applicable ODR rules. Generation
  is optional and must be deterministic and validated when used.
- **MOD-017** — Public headers MUST be self-contained, minimally dependent,
  installed intentionally, and limited to the documented consumer contract.
  Keep private implementation and internal module interfaces private. Header
  compatibility does not imply support for an older ISO C++ revision or a
  stable cross-compiler ABI; declare each promise independently.
- **MOD-018** — Document supported import/include modes, mixing restrictions,
  symbol ownership and compatibility/version policy. Verify independently
  built installed-package consumers for every advertised mode and supported
  configuration; if mixing modes is supported, verify a multi-TU linked
  consumer and review ownership/ODR beyond successful linking. Follow
  BLD-020 and VER-019. See `docs/agent/LIBRARY_AND_SDK_DESIGN.md`.

- **MOD-019** — Keep public textual compatibility includes at intentional
  API/ABI boundaries. Internal module units SHOULD import a cohesive bridge
  or the owning named module rather than repeatedly include SDK public headers.
  Any additional inclusion MUST have a concrete ownership, reachability or
  toolchain justification. Standard and third-party headers remain distinct.
- **MOD-020** — Project-owned internal contracts and implementations MUST have
  named-module ownership and use imports for inter-module dependencies. A
  bridge exporting global-module entities MUST NOT be described as owning
  those entities; a public facade alone is not a module-native implementation.
- **MOD-021** — Export-using and equivalent global-module compatibility
  techniques MAY be used at explicitly documented boundaries when required
  to preserve public type identity. Distinguish global-module public entities
  from named-module-owned internal types. Never duplicate definitions across
  attachments or infer identity from matching generated tokens.
- **MOD-022** — Select the ownership strategy before growing a dual-interface
  SDK: native named-module-owned API with optional import-based headers or
  distinct adapters/variants, or canonical global-module public entities with
  a qualified bridge when justified by consumer or existing ABI requirements. Document any
  unavoidable repeated textual includes, their scope and removal criteria.
  Do not silently replace existing API/ABI or mixed-consumer contracts.
- **MOD-023** — Verify the actual import graph and implementation ownership,
  not file extensions or a count of modules. Check standalone and installed
  consumer modes and mixed translation units when promised. Review attachment,
  lookup, reachability and ODR independently of compiler acceptance.
- **MOD-024** — Evaluate repeated parsing, BMI dependencies and build fan-out
  when choosing a bridge. Prefer cohesive, minimal compatibility boundaries;
  do not claim improved build performance without comparable measurements.
  Retain justified exceptions rather than forcing unsupported header units
  or breaking correct consumer contracts.
- **MOD-025** — New project-owned public and internal APIs SHOULD use native
  named-module ownership, with declarations in owning interfaces and behavior
  in implementation units. Select a different public attachment only when
  consumer requirements, ABI or toolchain evidence justify it. This is a
  repository architecture preference, not an ISO requirement.
- **MOD-026** — Classify every public header as import-based (requires module
  support and build dependency discovery) or independently textual (does not
  require the consumer to import modules). An import-based header MAY contain
  a guarded import of a public module at global namespace scope. It is not a
  header unit and MUST NOT be advertised as module-free compatibility.
- **MOD-027** — Prefer bottom-up modularization for new module-capable SDKs:
  native interfaces own the entities; optional import-based headers reference
  those interfaces, without repeating declarations or implementation. Do not
  add such headers without a consumer need. Use distinct adapter types, a
  defined ABI or qualified variants for independently textual consumers when
  needed; retain a justified global-module bridge if better fits the contract.
- **MOD-028** — A public facade SHOULD re-export cohesive owning modules
  rather than wrap project headers. Header-based export-using or explicit
  linkage-specification designs remain permitted when justified and qualified
  under MOD-016 and MOD-021. Do not silently migrate established attachment,
  API or ABI merely to match the greenfield preference.
- **MOD-029** — Implement non-trivial members of named-module-owned types in
  implementation units of the owning module. A non-partition declaration
  `module M;` implicitly imports its primary interface; do not include a
  project header to redeclare its interface. Partitions obey their separate
  import rules. Direct standard/third-party dependencies and explicit external
  adapters remain legitimate.
- **MOD-030** — Specify source compatibility, language/toolchain/build-system
  requirements, type identity, same-program mixing and binary ABI separately.
  An import-based header retains the imported entities but does not guarantee
  independent textual consumption or cross-toolchain binary compatibility.
  Validate dependency discovery and installed consumers of each promised mode
  under BLD-020 and VER-019; require approved migration for broken contracts.

Illustrative layout for a project with a cohesive source subtree (for example,
platform-specific implementations):

```text
src/
  project/
    project.cppm
    project.cpp
    project_platform.cppm
    project_platform_macos.cpp
    project_platform_windows.cpp
    project_platform_linux.cpp
```

This is not a mandatory repository-name directory. Under ARC-007, group
sources by responsibility; a single-library SDK may place its public entry
module directly under `src/` and its owning modules in responsibility
subdirectories. A project-name subtree is justified when it separates
multiple components or platform implementations. Keep the documented
`include/<library>/` public prefix when headers are provided. Physical paths
do not determine named-module ownership. Do not rename existing public
modules or header include paths solely to match a directory example.

See `docs/agent/MODULES.md` and
`docs/agent/LIBRARY_AND_SDK_DESIGN.md`.

---
