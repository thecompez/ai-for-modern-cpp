# AGENTS.md

# Modern C++ Agent Knowledge Contract

This file is the canonical repository-wide instruction contract for AI coding
agents. Every agent must read it before planning, editing, reviewing, testing,
or releasing work in this repository.

The repository is not primarily an application or a generic project scaffold.
It is an executable reference that teaches AI agents how to reason about,
design, change, verify, and report work in a modern C++ repository. The source
code proves that the rules compile; the documentation explains the decisions;
the evals test whether an agent applies them correctly.

Primary references:

- ISO C++ Core Guidelines: https://isocpp.org/guidelines
- C++ language attributes: https://cppreference.com/cpp/language/attributes
- C++20/23/26 feature and compiler support: https://en.cppreference.com/cpp/compiler_support
- C++20 features: https://en.cppreference.com/cpp/20
- C++23 features: https://en.cppreference.com/cpp/23
- C++26 features: https://en.cppreference.com/cpp/26
- C++ Core Guidelines source: https://github.com/isocpp/CppCoreGuidelines
- C++ language status: https://isocpp.org/std/status
- CMake documentation: https://cmake.org/cmake/help/latest/

---

## 1. Normative Language And Authority

The words **MUST**, **MUST NOT**, **SHOULD**, **SHOULD NOT**, and **MAY** are
normative.

- **MUST / MUST NOT**: required for acceptance unless a higher-priority human
  instruction explicitly overrides the rule.
- **SHOULD / SHOULD NOT**: the default; deviations require a concrete reason.
- **MAY**: optional and context-dependent.

`AGENTS.md` is the canonical policy. Files under `docs/agent/` provide required
task-specific detail. If a detailed guide conflicts with this file, this file
wins and the conflict must be reported and corrected.

Rule identifiers are stable review handles. Agents should cite them when
explaining a decision or reporting a violation.

---

## 2. Repository Knowledge Model

- **KNO-001** — The repository MUST optimize for teaching reliable agent
  behavior, not accumulating unrelated product features.
- **KNO-002** — Production code MUST act as an executable proof of documented
  rules.
- **KNO-003** — Correct/incorrect examples MUST live in documentation unless
  they are expected to compile and are verified by the build.
- **KNO-004** — Repeated human corrections MUST be evaluated for promotion into
  a durable rule, review check, pattern, or eval scenario.
- **KNO-005** — Policy changes MUST update every affected knowledge surface:
  canonical rules, task guide, review checklist, examples, and evals.

### Project Initiation Gate

- **INI-001** — Before creating a new product, application, service, library,
  tool, repository, or implementing an idea, an agent MUST establish a
  human-approved project name. If the request does not provide an unambiguous
  name, the agent MUST ask for it as a blocking question and wait for the
  answer before writing code or creating project files.
- **INI-002** — While the project name is unresolved, an agent MUST NOT
  initialize a repository, generate an archive, create or edit production
  files, or invent CMake project names, target names, module prefixes, QML
  URIs, bundle identifiers, package identifiers, namespaces, or branding.
  Read-only discovery and requirements discussion MAY continue.
- **INI-003** — An explicit name in the request or an established name in an
  existing repository satisfies the gate. Agents MUST NOT ask again without a
  concrete naming conflict, and MUST NOT substitute placeholders such as
  `MyApp`, a feature description, or an invented marketing name for human
  approval.
- **INI-004** — When this repository is used as an external engineering
  authority, the agent MUST identify the exact repository revision it read and
  the routed guides it applied. A link or citation alone is not evidence that
  the current contract was loaded. If the required revision or guides cannot be
  read, implementation MUST stop and the limitation MUST be reported.

The knowledge architecture is described in
[`docs/agent/README.md`](docs/agent/README.md).

---

## 3. Task Routing

After reading this file, read only the guides required for the task.

| Task | Required guide |
|---|---|
| Start a new product, project, repository, or idea implementation | `docs/agent/START_PROJECT.md` before every other routed guide |
| Understand repository structure or introduce a subsystem | `docs/agent/ARCHITECTURE.md` |
| Add or change a C++ module | `docs/agent/MODULES.md`, `docs/agent/NAMING.md`, `docs/agent/SYNTAX_AND_STYLE.md`, and `docs/agent/SOURCE_LAYOUT.md` |
| Write or review C++ syntax, identifiers, or formatting | `docs/agent/SOURCE_LAYOUT.md`, `docs/agent/SYNTAX_AND_STYLE.md` and `docs/agent/NAMING.md`; also `docs/agent/ATTRIBUTES.md` when attributes are involved |
| Design or review aggregates, domain values, metadata, or static architectural contracts | `docs/agent/DATA_MODELING.md`, `docs/agent/API_DESIGN.md`, and applicable safety/performance guides |
| Design or review a public API | `docs/agent/API_DESIGN.md`, `docs/agent/ERRORS_AND_RESOURCES.md`, and `docs/agent/ATTRIBUTES.md` for attribute contracts; `docs/agent/SAFETY_AND_LIFETIME.md` when borrowing or concurrency applies |
| Add or audit C++ attributes, annotations, or attribute portability | `docs/agent/ATTRIBUTES.md` and `docs/agent/SYNTAX_AND_STYLE.md` |
| Add ownership, handles, files, sockets, or threads | `docs/agent/ERRORS_AND_RESOURCES.md` and `docs/agent/SAFETY_AND_LIFETIME.md` |
| Process untrusted data, binary packets, ranges, coroutines, integer sizes or concurrent state | `docs/agent/SAFETY_AND_LIFETIME.md` |
| Write or review containers, indexing, iterator stability, arithmetic, object lifetime or UB-prone operations | `docs/agent/SAFETY_AND_LIFETIME.md` and `docs/agent/PATTERNS.md` |
| Select a C++20/23/26 language or library feature | `docs/agent/CPP20_26_FEATURES.md`, `docs/agent/MODERN_LANGUAGE.md`, and applicable safety/attribute guides |
| Design or review declaration ownership, I/O, time, string literals, deleted operations, diagnostics or assembly | `docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md` and the applicable module, safety, attribute or platform guides |
| Audit obsolete APIs, compatibility or migrate a C++ standard | `docs/agent/COMPATIBILITY_AND_MIGRATION.md`, `docs/agent/MODERN_LANGUAGE.md`, and `docs/agent/CPP20_26_FEATURES.md` |
| Any C++ design, implementation, refactor or review | `docs/agent/CORE_GUIDELINES.md` and applicable routed guides |
| Investigate performance, optimize a hot path, or change performance-sensitive code | `docs/agent/PERFORMANCE.md`, `docs/agent/CORE_GUIDELINES.md`, and applicable safety/verification guides |
| Add OS-specific behavior | `docs/agent/PLATFORM_BOUNDARIES.md` |
| Create, replace, package, or verify application icons or in-application brand marks | `docs/agent/APP_ICONS_AND_BRANDING.md`, `docs/agent/PLATFORM_BOUNDARIES.md`, and `docs/agent/QT_QUICK_UI.md` when the mark appears in the interface |
| Select the interface for an unspecified user-facing interactive application | `docs/agent/QT_QUICK_UI.md` and `docs/agent/ARCHITECTURE.md` |
| Design or implement a Qt graphical interface | `docs/agent/QT_QUICK_UI.md`, `docs/agent/ARCHITECTURE.md`, and `docs/agent/NAMING.md` |
| Generate a new Qt Quick/C++ project baseline | `docs/agent/PROJECT_CMAKE_BASELINE.md`, `docs/agent/QT_QUICK_UI.md`, and `docs/agent/CMAKE_AND_TOOLCHAINS.md` |
| Change CMake, compilers, modules, or standard-library integration | `docs/agent/CMAKE_AND_TOOLCHAINS.md` |
| Add or change behavior | `docs/agent/TESTING_AND_VERIFICATION.md` |
| Start or resume a continuous project/roadmap mission (`execute`, `resume`) | `docs/agent/EXECUTION_DISCIPLINE.md`, `docs/agent/ROADMAP_AND_STATUS.md`, and the project's canonical roadmap/checkpoint |
| Create, update, audit or display a roadmap, phase status or project progress (`status`) | `docs/agent/ROADMAP_AND_STATUS.md` and canonical project evidence |
| Control exploration, tool usage, subagents, or verification cost | `docs/agent/EXECUTION_DISCIPLINE.md` |
| Diagnose a known build or module failure | `docs/agent/COMMON_FAILURES.md` |
| Learn approved and forbidden code shapes | `docs/agent/PATTERNS.md` |
| Review a change | `docs/REVIEW.md` and all guides touched by the diff |
| Evaluate agent behavior | `evals/README.md` and the relevant scenario suite |

Do not load every detailed guide by default. Route by task, then read each
selected guide completely.

---

## 4. Required Agent Loop

Every implementation increment MUST follow this loop. Classify the requested
scope as a bounded task or an authorized continuous mission under `EXE-001`
before starting. The inner loop does not define mission termination:

```text
Read the request and applicable rules
Pass the project initiation gate when creating a new product or project
Inspect the current diff and working tree
Locate the owning subsystem and module boundary
Search existing contracts for semantic reuse before adding new behavior (ARC-008)
For storage changes, read the persistence guide and inspect mapping, target, migration and transaction contracts (DB-001 through DB-010)
Read only the relevant implementation, tests, and routed guides
Classify the verification level and important assumptions
Assess applicable Core Guidelines and performance costs for C++ changes
Make the smallest correct change
Run the smallest verification gate that proves the changed surface
Inspect the first causal failure
Fix and rerun from the earliest stage invalidated by that fix
Escalate verification only when risk, uncertainty, or changed scope requires it
Review the final diff
Record exact evidence and anything not verified
Bounded task: report and stop
Continuous mission: checkpoint, deliver if authorized, select next eligible increment, repeat
```

- **SCP-001** — Agents MUST inspect before editing and MUST NOT guess project
  behavior.
- **SCP-002** — Agents MUST preserve unrelated human changes in a dirty working
  tree.
- **SCP-003** — Agents MUST make the smallest coherent change that fully solves
  the request.
- **SCP-004** — Broad rewrites, dependency additions, API renames, and formatting
  churn require explicit justification.
- **SCP-005** — Diagnosis does not authorize implementation unless the user also
  asks for a fix.
- **SCP-006** — No agent may claim success before collecting real verification
  evidence.

---

## 5. Execution And Resource Discipline

Reliable engineering does not require unbounded exploration. The default is one
focused agent, routed reading, and evidence proportional to the changed surface.

- **EFF-001** — A single-agent workflow is the default for implementation,
  debugging, UI work, build diagnosis, testing, and review.
- **EFF-002** — Agents MUST NOT create subagents, parallel reviewers, or
  delegated investigations for routine scoped work. Delegation requires
  genuinely independent scopes whose parallel execution materially improves the
  result.
- **EFF-003** — Every delegated scope MUST have an explicit question, bounded
  file or subsystem surface, and stop condition. Agents MUST NOT recursively
  delegate review or exploration.
- **EFF-004** — Repository-local source, tests, build metadata, issue context,
  and checked-in documentation take priority over web research. External search
  is justified only when current external documentation, API behavior, or
  toolchain facts are required.
- **EFF-005** — Agents MUST use targeted search before broad reads and MUST NOT
  repeatedly read unchanged files, guides, logs, or diffs without a concrete
  new question.
- **EFF-006** — Generated files, build trees, vendored dependencies, caches,
  package outputs, and third-party source trees are excluded from discovery
  unless evidence directly implicates them.
- **EFF-007** — Discovery MUST stop once the owning subsystem, relevant contract,
  change surface, and verification path are known.
- **EFF-008** — Agents MUST NOT perform opportunistic refactoring, unrelated
  cleanup, speculative redesign, or broad review during a scoped task.
- **EFF-009** — A compatible configured build tree SHOULD be reused for
  incremental verification. Clean configuration is reserved for changes that
  invalidate build-system/toolchain state or for the final product gate.
- **EFF-010** — Once an explicitly bounded task is implemented, the required
  verification level passes, and the final diff is reviewed, the agent MUST
  stop instead of continuing exploratory or cosmetic work. For a continuous
  mission this is an increment boundary, not a termination condition; apply
  `EXE-001` through `EXE-008` instead of stopping the mission.

### Continuous Mission Execution

- **EXE-001** — Distinguish bounded tasks from continuous missions. A standalone
  case-insensitive `execute` or `resume` in an established project context,
  or an explicit broad implementation/continuation request for the approved
  roadmap, activates continuous execution. Quoted examples, read-only review,
  and narrow requests MUST NOT implicitly activate or expand the mission.
  Preserve `INI-001` through `INI-004`, user scope and higher-priority limits.
- **EXE-002** — Use the project's canonical roadmap, dependency graph and
  acceptance gates; establish or reuse a persistent execution protocol and
  checkpoint in the consumer repository. Default paths are
  `docs/ROADMAP.md`, `docs/EXECUTION_PROTOCOL.md`, and
  `docs/EXECUTION_STATE.md`; reuse equivalent existing owners. Never duplicate
  progress registers, invent approved scope, or treat this knowledge repository
  as the consumer project's product backlog.
- **EXE-003** — `execute` activates the approved mission without resetting
  progress. `resume` recovers the checkpoint and reconciles it with current
  Git, working tree, actual evidence and active process ownership. Missing or
  stale checkpoints MUST be reconstructed from available evidence rather than
  restarting completed work or requiring the original prompt. Do not guess
  the project when context is ambiguous.
- **EXE-004** — Select the highest-priority dependency-ready coherent increment;
  inspect owners, implement, verify, repair, review, record evidence and
  checkpoint, deliver under `CHG-001` through `CHG-004`, then immediately
  select the next eligible increment, package, phase or release gate.
  Successful build, test, commit, push, milestone, progress message or completed
  package MUST NOT end an active continuous mission. Do not ask for routine
  continuation or approval between eligible increments.
- **EXE-005** — Maintain a durable, evidence-linked checkpoint at meaningful
  boundaries and before yielding when possible: observed revision/branch,
  active scope and task, working-tree/delivery state, accepted evidence,
  unresolved blockers, active process identifiers if available, and the exact
  next executable action. Protect unrelated work, secrets and concurrent
  ownership; use atomic persistence where supported. Do not invent evidence.
- **EXE-006** — Bound retries; diagnose causal failures, rerun invalidated gates,
  and continue independent eligible work when a dependency is genuinely
  blocked. Never bypass acceptance or weaken tests. Keep verification levels,
  risk gates and release qualification independent of task counts. Neither
  command grants new production, destructive, publishing or Git permissions;
  `SEC-*` and `CHG-*` still apply. Delivery is only performed when authorized.
- **EXE-007** — Terminate only on completion of the authorized mission, explicit
  pause/stop or bounded-scope completion, no remaining eligible independent
  work, or an actual execution/resource/permission/safety/time-budget limit.
  Persist the recovery point where possible; otherwise report what is known.
  A repository contract cannot create another session or extend platform limits.
- **EXE-008** — Keep required progress notifications concise and non-blocking;
  continue work after intermediate updates. At actual termination report
  observed accepted increments, revision/delivery status, verification and
  unverified gates, blockers and exact next action. Never promise background
  execution or autonomous restart without a supported mechanism.

### Roadmap and Visual Development Status

- **RDM-001** — Every approved product implementation MUST establish or reuse
  a canonical project roadmap and a readable visual status overview, linked
  from the project README and agent instructions. Default owner is
  `docs/ROADMAP.md`; a separate `docs/STATUS.md` MAY be a derived view, never
  a competing source of truth. Apply this to existing projects when adopting
  continuous governance; do not create project files before INI-* permits it.
- **RDM-002** — Record stable phase/package IDs, approved scope, dependencies,
  priorities, acceptance criteria, evidence and explicit state. Distinguish
  planned, ready, in progress, blocked, implemented but unverified, verified,
  and deferred/out-of-scope work. Never delete or renumber accepted baseline
  IDs to manufacture progress. Record approved scope changes and preserve
  separate baseline versus added/removed scope accounting.
- **RDM-003** — Show overall and per-phase verified/total counts, percentage
  and readable progress bars; show the active phase/package, next eligible
  action, blockers and last observed revision/evidence. Use one canonical
  task source and deterministic derivation; include a dependency/phase
  diagram (Mermaid or equivalent) plus a text/table fallback. Status must
  be understandable without color, accessible in light/dark rendering,
  and readable on narrow displays. Do not require a live dashboard service.
- **RDM-004** — Count only acceptance-verified in-scope work against an explicit
  denominator. State whether progress is unweighted package coverage or an
  explicitly approved weighted metric; never present it as effort, schedule,
  release readiness or a promise. Keep independent release/security/platform
  gates visible; unknown or not applicable denominators are not 100%.
  Reopen stale or regressed evidence when necessary. Never round a partial
  result to 100% or count a partial slice as its completed parent.
- **RDM-005** — Update canonical task state and derived visual status at every
  accepted increment, scope/state transition and before yielding when possible;
  synchronize checkpoint and evidence, and validate counts, IDs, dependencies,
  links and rendering. Standalone `status` in an established project is a
  read-only snapshot request, not a new implementation or deployment request.
  Report stale/unavailable data explicitly; do not interrupt an active owner
  or mutate files merely to answer status.

See `docs/agent/EXECUTION_DISCIPLINE.md` and
`docs/agent/ROADMAP_AND_STATUS.md`.

---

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

- **ARC-008** — Before adding or changing a reusable rule, validation policy,
  arithmetic operation, identity/value contract or cross-cutting mechanism,
  agents MUST search existing owners and consumers for semantic equivalents.
  One rule MUST have one canonical implementation at the narrowest stable
  owner; consume it instead of copying it. Share primitives and compose
  explicitly distinct policies rather than merging superficially similar
  semantics. Do not create a generic dumping ground or erase necessary
  domain boundaries. Independent trust-boundary enforcement (including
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
  rollback and unknown-commit semantics across persistence refactors.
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
- **MOD-002** — Exported declarations MUST live in `.cppm` files.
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
  compatibility boundaries; it is not the default project architecture.
- **MOD-008** — Any header boundary MUST be isolated, documented, and kept out
  of domain logic.
- **MOD-009** — Project-owned production boundaries MUST use C++ modules.
  Standard-library integration MUST NOT cause a fallback to project headers or
  classic header/source architecture.
- **MOD-010** — The repository proof and default generated projects MUST use
  minimal owning standard headers. An explicitly approved CMake 4.5+ project
  MAY use non-experimental `import std;` after full compiler, standard-library,
  generator, clean-build, and test verification per
  `docs/agent/IMPORT_STD_CMAKE45.md`. Project-owned `.cppm` modules remain mandatory.
- **MOD-011** — In a module unit, standard-library headers MUST appear
  in the global module fragment after `module;` and before the named module
  declaration. They MUST NOT be textually included inside the named module
  purview.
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

Preferred layout:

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

See `docs/agent/MODULES.md`.

---

## 8. Naming Rules

- **NAM-001** — Module names MUST be dotted, lowercase, stable,
  domain-oriented, and contain no underscore.
- **NAM-002** — Namespaces MUST mirror module identity.
- **NAM-003** — Types, classes, concepts, and enum-class enumerators MUST use
  PascalCase.
- **NAM-004** — Functions, parameters, and local variables MUST use
  lowerCamelCase.
- **NAM-005** — Private and protected non-static data members MUST use the
  `m_` prefix followed by lowerCamelCase.
- **NAM-006** — Identifiers ending in `_` are forbidden for project-owned data
  members.
- **NAM-007** — Reserved identifiers and keyword workarounds such as `delete_`,
  `class_`, `_Name`, and `__name` MUST NOT be introduced.
- **NAM-008** — File names MAY use underscores when useful; the module identity
  inside the source remains dotted.
- **NAM-009** — Multiword identifiers MUST preserve word boundaries through the
  required casing; do not collapse `expressionText` into `expressiontext`.
- **NAM-010** — Acronyms MUST be treated as words: use `HttpClient`, `UserId`,
  and `parseJson`, not `HTTPClient`, `UserID`, or `parseJSON`.
- **NAM-011** — Boolean names SHOULD read as predicates, such as `isReady`,
  `hasValue`, `canRetry`, or `shouldClose`.
- **NAM-012** — QML types and files MUST use PascalCase; QML `id` values,
  properties, signals, handlers, and JavaScript functions MUST use lowerCamelCase.

Correct:

```cpp
export module modern.cpp.agent;

export namespace modern::cpp::agent {
enum class StandardLevel { Cpp20, Cpp23, Cpp26 };

class Expression final {
private:
    std::string m_expressionText;
};
}
```

Incorrect:

```cpp
enum class ErrorCode { empty_expression };

class Expression final {
private:
    std::string my_member;
    std::string mymember_;
};
```

See `docs/agent/NAMING.md`.

---

## 9. Syntax And Style Rules

Modern syntax is a correctness and readability contract, not optional polish.

- **SYN-001** — Function return syntax MUST optimize readability rather than
  enforce one mechanical form. Leading return types SHOULD be used for simple,
  immediately recognizable results such as `void`, `bool`, numeric types, and
  short domain types. Trailing return types SHOULD be used when required by the
  language or when they materially improve a dependent, complex, or multiline
  declaration.
- **SYN-002** — Variables MUST be initialized at declaration; default member
  initializers SHOULD establish safe object state.
- **SYN-003** — Use `const`, `constexpr`, `consteval`, and `constinit` whenever
  their guarantees accurately express the intended lifetime and mutability.
- **SYN-004** — Enumerations MUST use `enum class`; enumerator cases MUST follow
  `NAM-003`, including in every `switch` label.
- **SYN-005** — Use `nullptr`, never `NULL` or integer zero as a null pointer.
- **SYN-006** — C-style and functional-style casts are forbidden; use the
  narrowest named C++ cast and justify `reinterpret_cast`.
- **SYN-007** — Single-argument constructors MUST be `explicit` unless implicit
  conversion is the documented purpose of the type.
- **SYN-008** — Results whose loss can hide an error or skip required work MUST
  be marked `[[nodiscard]]`. This includes recoverable error/status results and
  meaningful query/computation results whose discard is likely a bug. Do not
  mark every non-`void` function mechanically: optional informational returns
  from side-effect operations (including assignment operators) SHOULD NOT be
  marked. An intentional discard MUST be safe under the documented contract,
  explicit, and justified; it MUST NOT conceal a required error check. See
  `docs/agent/ATTRIBUTES.md` for function/type placement, source references,
  and the Core Guidelines ES.48 deliberate-discard policy.
- **SYN-009** — Overriding virtual functions MUST use `override`; types and
  functions that are intentionally not extensible SHOULD use `final`.
- **SYN-010** — Prefer brace initialization when it prevents narrowing or
  establishes an explicit initial state.
- **SYN-011** — Macros MUST NOT implement constants, types, functions, or
  business logic when a language feature can express the same intent.
- **SYN-012** — Declare one logical object per statement and avoid hidden
  mutation, comma expressions, and dense clever expressions.
- **SYN-013** — `using namespace` is forbidden at namespace scope in project
  code; narrow function-local usage MAY be accepted when unambiguous.
- **SYN-014** — Use `noexcept` only when the contract can be upheld; destructors
  and move operations SHOULD state the guarantee when it affects generic code.
- **SYN-015** — Braces are required for control-flow bodies, including
  single-statement branches and loops.
- **SYN-016** — Class declarations SHOULD order access sections as `public`,
  `protected`, then `private`; behavior precedes data, and invariant-bearing
  data MUST remain private.
- **SYN-017** — Use `using` aliases instead of `typedef` for project-owned type
  aliases.
- **SYN-018** — Constructor initializer lists MUST follow data-member declaration
  order and MUST NOT perform hidden unrelated work.
- **SYN-019** — Lambda captures MUST make lifetime intent clear; stored or
  asynchronous lambdas MUST NOT capture short-lived objects by reference.
- **SYN-020** — `auto` SHOULD remove repetition without hiding important domain,
  ownership, or conversion semantics.
- **SYN-021** — Prefer range-based loops and standard range algorithms when they
  express iteration more directly without weakening clarity or portability.
- **SYN-022** — Source units SHOULD follow a stable reading order: module
  declaration/imports, namespace, public or member definitions, private helpers,
  then the smallest composition entry point where applicable.
- **SYN-023** — New project-owned formatted console output MUST use
  `std::print` or `std::println`. Stream insertion with `std::cout`,
  `std::cerr`, or `std::clog` is forbidden for ordinary output; a stream-only
  compatibility boundary requires an explicit local justification.
- **SYN-024** — Independent namespace-scope declarations and definitions MUST
  be separated by exactly one blank line, including their attached Doxygen
  blocks. Keep related members and contiguous imports/includes together; use
  one blank line between logical member groups. Contiguous assertions for the
  same contract may form one group. Do not insert blank lines
  between a documentation block, template/attributes and its declaration.
- **SYN-025** — Use conventional horizontal spacing: around binary and
  assignment operators, after commas, and between keywords and control-flow
  parentheses. Keep reference/pointer declarators attached to their type;
  never minify statements or alias declarations.
- **SYN-026** — Nonempty classes, structs, enums and function bodies MUST use
  multiline blocks, with one member or enumerator per line. Empty marker
  types may remain compact. Wrap long aliases, signatures and parameter lists
  at logical boundaries; name public API parameters where meaningful.
- **SYN-027** — Separate the file documentation, global module fragment,
  includes, named module declaration, imports and namespace by one blank line
  when present. Preserve correct module grammar and dependency order;
  never insert an unnecessary global fragment for import-only modules.
- **SYN-028** — Attach English Doxygen directly to exported public declarations
  (API-001). Separate brief/details with a documentation paragraph when useful;
  document meaningful parameters, results, errors and ownership. Preserve
  factual file-header authorship, dates and licensing; never invent metadata.
- **SYN-029** — Use four-space indentation, no indentation tabs, no trailing
  whitespace, attached class/namespace/control braces and a separate opening
  brace for multiline function definitions. Target 100 columns; avoid forced
  wrapping that damages meaning, macros, literals or tooling.
- **SYN-030** — Apply the repository's versioned `.clang-format` and complementary
  layout checks to project-owned .cppm/.cpp/.hpp/.h sources before delivery.
  Formatting and Doxygen review are acceptance criteria, not optional polish.
  Exclude generated/vendor sources; report unsupported formatter syntax or
  legitimate local exceptions rather than rewriting semantics. Read
  `docs/agent/SOURCE_LAYOUT.md` for the check commands and limitations.

Correct:

```cpp
void inputDecimalPoint();

[[nodiscard]] auto parseExpression(std::string_view text)
    -> std::expected<Expression, ErrorCode>;

std::println("Result: {}", result);

switch (errorCode) {
case ErrorCode::EmptyExpression:
    return "Expression must not be empty.";
case ErrorCode::InvalidToken:
    return "Expression contains an invalid token.";
}
```

See `docs/agent/SYNTAX_AND_STYLE.md`.

---


## 9A. Standard Attribute Discipline

An attribute expresses a **true, useful, legally placed contract**, not a
badge of modernity. All `ATTR-*` rules apply to the actual project language
standard and supported compilers. See `docs/agent/ATTRIBUTES.md` for the
complete standard-attribute matrix, examples, portability, and evidence.

- **ATTR-001** — Agents MUST choose each attribute by semantic contract and
  permitted declaration/statement target. Blanket annotation is forbidden.
- **ATTR-002** — Agents MUST verify standard version, syntax, placement,
  compiler support, and fallback before introducing an attribute; C++26
  reference support MUST NOT be assumed in C++20/23 derived code.
- **ATTR-003** — Significant results MUST follow `SYN-008`. Suppression of
  `[[nodiscard]]` on mandatory errors is forbidden. Deliberate safe discards
  require review; prefer `std::ignore` per Core Guidelines ES.48 to casts.
- **ATTR-004** — `[[noreturn]]` MUST be used only when all execution paths
  never return normally and its first declaration agrees with the contract.
- **ATTR-005** — `[[deprecated("reason")]]` SHOULD accompany a deliberate
  public API migration with an actionable replacement, not arbitrary old code.
  Record migration scope, compatibility period/removal criteria and owner;
  do not attempt to undo deprecation by a later unannotated declaration.
- **ATTR-006** — Unused parameters SHOULD be unnamed. `[[maybe_unused]]`
  SHOULD be used only for legitimate conditionally unused entities and MUST
  NOT conceal dead or forgotten logic.
- **ATTR-007** — `[[fallthrough]];` MUST mark only intentional fallthrough
  to the next switch label, using the required null-statement form.
- **ATTR-008** — `[[likely]]`/`[[unlikely]]` SHOULD be added only after
  representative profiling demonstrates value; speculative hints are forbidden.
- **ATTR-009** — `[[no_unique_address]]` MUST have an intentional layout
  reason and verified address/ABI/compiler behavior; space savings are not
  guaranteed.
- **ATTR-010** — `[[assume(expr)]];` MUST NOT be used for input validation
  or unsupported assumptions; any use requires a proof that the predicate
  holds on every reaching path and evidence of benefit.
- **ATTR-011** — `[[indeterminate]]` MUST NOT be introduced in ordinary
  production code; narrowly reviewed C++26 low-level exceptions require
  initialized-before-read evidence and must respect `SYN-002`.
- **ATTR-012** — Removed C++26 `[[carries_dependency]]` MUST NOT be added
  to new code; pre-C++26 legacy retention requires a specific justification.
- **ATTR-013** — TM TS `[[optimize_for_synchronized]]` and vendor attributes
  (`gnu::`, `clang::`, `msvc::`) MUST NOT enter portable core code without
  an approved, isolated toolchain boundary and verified fallback.
- **ATTR-014** — `alignas` is a separate alignment specifier, not a
  `[[...]]` attribute. Use it only for measured/required alignment contracts;
  do not classify `override`, `final`, `noexcept` or `explicit` as attributes.

---

## 10. API And Compile-Time Rules

- **API-001** — Every exported class, function, enum, concept, and public data
  structure MUST have English Doxygen documentation.
- **API-002** — Public APIs MUST communicate ownership, lifetime, optionality,
  and failure explicitly.
- **API-003** — Use `std::span` for non-owning contiguous views and
  `std::string_view` for read-only strings only when lifetime is clear.
- **API-004** — Use `std::optional` for optional values and `std::variant` for
  closed alternatives.
- **API-005** — Generic public APIs MUST use meaningful concepts when an
  operation set or type category affects correctness.
- **API-006** — Prefer compile-time enforcement when the rule is knowable at
  compile time and produces a useful diagnostic.
- **API-007** — Concepts MUST express real contracts and MUST NOT be decorative.
- **API-008** — Use `constexpr`, `consteval`, `constinit`, ranges, and coroutines
  only when they improve correctness or clarity.

- **API-009** — For a value with a reusable intrinsic invariant or distinct
  semantic meaning, prefer a strong value type with checked construction
  and invariant-preserving copy/move/assignment. Use constrained generic
  policies only when actual callers share a meaningful contract. A concept
  checks type-level requirements, not untrusted runtime values, authorization,
  persistence state or semantic purity. Reject invalid runtime data with
  typed failures at trust boundaries. Test negative construction, type
  substitution, lifetime and boundary behavior; do not add decorative templates
  or blanket validation frameworks.

See `docs/agent/API_DESIGN.md`.

## 10A. Modern Data Modeling And Static Architecture

- **MDL-001** — Prefer transparent aggregates for passive data whose public
  state does not conceal an invariant. Do not add constructors merely for
  member assignment; use `final` only when derivation is intentionally
  forbidden. Types that own invariants MUST encapsulate their state and
  enforce valid construction (API-009, SYN-016).
- **MDL-002** — Initialize members deliberately, using safe semantic defaults
  or explicitly required construction. Prefer C++20 designated initializers
  for readable nontrivial aggregate construction; designators follow member
  declaration order. Omitted members MUST have a meaningful default or be
  rejected at the applicable validation boundary. Never invent an enum's zero
  value or a valid-looking default to conceal missing required data.
- **MDL-003** — Compose related fields into meaningful value types; represent
  genuine absence with `std::optional<T>`, not magic sentinel values or
  independently mutable flags and payloads. Use `std::variant` for exclusive
  alternatives and `std::expected` for recoverable failure. Preserve existing
  wire/storage sentinels at compatibility boundaries only when required.
- **MDL-004** — Distinguish semantic quantities, identifiers, units and version
  numbers where mixing them is erroneous. Select numeric width and signedness
  from range, arithmetic and format requirements; fixed-width integers are
  not a universal upgrade. Strong types MUST enforce intrinsic invariants
  when promised; an aggregate wrapper alone provides distinction, not validity.
- **MDL-005** — Prefer Rule of Zero value semantics. For borrowed members
  (`std::string_view`, `std::span`), prove storage lifetime and invalidation
  across all copies and uses; own the data when that proof is unavailable.
  Neither `constexpr` nor a type trait proves borrowed lifetime in general.
- **MDL-006** — Use `constexpr`, `consteval`, `static_assert`, type traits and
  meaningful concepts to enforce actual compile-time architectural contracts.
  Assert aggregate status, layout, triviality or move guarantees only when a
  consumer depends on them. Validate constant metadata values separately and
  validate untrusted runtime inputs at their boundary; do not mistake a type
  property for a value invariant.
- **MDL-007** — Treat size, alignment, padding, triviality and ABI as explicit
  requirements only where needed. Measure on supported targets before claiming
  a layout/performance improvement. Trivially copyable or standard-layout
  types are not inherently portable serialized formats or stable ABI; never
  serialize borrowed pointers or raw object representations as portable data.
- **MDL-008** — Use C++26 reflection for metadata or structural validation only
  when it materially simplifies an actual requirement and the configured
  toolchain supports the needed feature. Follow FEAT-001–FEAT-006 and MOD rules;
  keep a verified portable path when required. Add relevant positive and
  negative tests; distinguish evaluated behavior from unverified examples.

See `docs/agent/DATA_MODELING.md`.

---

## 11. Error And Resource Rules

- **ERR-001** — Recoverable expected failures SHOULD use `std::expected` or the
  project equivalent.
- **ERR-002** — Exceptions MAY represent construction failure, violated
  invariants, or genuinely exceptional subsystem failures.
- **ERR-003** — Exceptions MUST NOT be ordinary control flow for expected
  outcomes unless the owning subsystem explicitly establishes that policy.
- **ERR-004** — Errors MUST NOT be swallowed, converted into fake success, or
  reduced to an unexplained `bool`.
- **ERR-005** — Logging and continuing is allowed only when continuation is
  demonstrably safe.
- **RES-001** — Every acquired resource MUST have deterministic RAII ownership.
- **RES-002** — Raw owning pointers and scattered manual cleanup are forbidden.
- **RES-003** — `new` and `delete` MAY appear only inside an isolated low-level
  ownership abstraction with tests and justification.
- **RES-004** — Move-only resource owners MUST make copy and move semantics
  explicit.
- **RES-005** — Files, sockets, handles, locks, threads, timers, and temporary
  directories are resources and follow the same ownership rules.

See `docs/agent/ERRORS_AND_RESOURCES.md`.

---

## 11A. Modern C++20+ Safety And Lifetime Rules

These rules are **risk-triggered**, not requests for blanket refactors.
They extend `API-*`, `ERR-*`, `RES-*` and `SYN-*`. Exact semantics,
examples, feature gates, and failure modes: `docs/agent/SAFETY_AND_LIFETIME.md`.

- **SAFE-001** — Untrusted indices, offsets, lengths, `std::span` and
  `std::mdspan` extents MUST be validated against live backing storage.
  A non-owning view or hardened STL MUST NOT be treated as bounds validation.
- **SAFE-002** — Views, references, ranges, iterators, borrowed callbacks
  and captures MUST NOT outlive their owners. Returned/retained temporaries,
  including across asynchronous work, require an explicit lifetime proof.
- **SAFE-003** — Integer size arithmetic, narrowing and allocation counts
  MUST be checked **before** overflow or conversion. C++26 `ckd_*` results
  MUST be checked (`true` means overflow); use safe C++20/23 fallbacks.
- **SAFE-004** — Untrusted input parsers MUST validate domain, encoding,
  bounds and required full consumption; binary serialization MUST explicitly
  handle endianness, representation, alignment and size.
- **SAFE-005** — Every recoverable failure MUST be observed, recovered or
  propagated using an appropriate result/error contract. A default value
  MUST NOT conceal failure; this complements `ERR-001` through `ERR-005`.
- **SAFE-006** — Concurrent tasks MUST have deliberate ownership, data
  synchronization and termination behavior. `std::jthread` cancellation
  is cooperative and MUST NOT be assumed to interrupt blocking work.
- **SAFE-007** — Coroutines and asynchronous tasks MUST own or prove the
  lifetime of all state across suspension, cancellation and destruction;
  coroutine handles and borrowed references MUST NOT leak.
- **SAFE-008** — Foreign/C output pointers MUST use matched release/deleter
  contracts. C++23 `std::out_ptr`/`std::inout_ptr` MAY be used only when
  reset, error, lifetime and ownership semantics are correct.
- **SAFE-009** — External strings MUST be treated as formatting **data**
  by default, not trusted format templates. Diagnostic paths, stack traces,
  user data and secrets MUST be bounded/redacted by the logging policy.
- **SAFE-010** — C++26 contracts (`pre`, `post`, `contract_assert`) MUST NOT
  replace input validation, authorization or recoverable runtime checks;
  evaluation may be disabled. Predicate side effects are forbidden.
- **SAFE-011** — Library hardening, debug checks and sanitizers are defense
  in depth, never a replacement for validating preconditions. A non-hardened
  library can still have UB and hardened violation can terminate.
- **SAFE-012** — Filesystem trust boundaries MUST defend traversal, symlink
  escape and check/open races; canonicalization alone is not a secure open.
  OS-dependent enforcement stays at `PLT-*` boundaries.
- **SAFE-013** — Security-sensitive changes MUST be tested against malformed,
  truncated, overflow and lifetime/concurrency failures. Available
  sanitizers SHOULD be run on relevant targets, and missing coverage MUST
  be reported, not presumed.

- **SAFE-014** — Container capacity MUST NOT be confused with live
  element count. `reserve()` does not construct elements: indexed access,
  `front()`, `back()`, and spans over container storage MUST refer only to
  existing elements. Choose construction, `emplace_back()`/`append_range()`,
  or `resize()` according to the required element lifetime.
- **SAFE-015** — Iterators, pointers, references and views MUST be revalidated
  after operations that may invalidate them (growth, `reserve()`, erasure,
  rehash, move or Qt implicit-sharing detachment). Each container's precise
  invalidation guarantees MUST be inspected; do not assume all invalidate alike.
- **SAFE-016** — Every read MUST target an initialized object whose lifetime
  has begun, within suitably sized/aligned storage and with a valid type and
  representation. Uninitialized reads, inactive-union access, invalid
  type-punning and unsupported casts MUST NOT be introduced.
- **SAFE-017** — Arithmetic and pointer operations MUST satisfy their language
  preconditions before evaluation: prevent signed overflow, zero division,
  invalid shifts, out-of-range float-to-integer conversions and invalid
  pointer arithmetic. Check edge cases such as minimum-signed / -1.
- **SAFE-018** — API preconditions MUST be established before access: never
  dereference null or end iterators, access `front()/back()` on empty
  containers, dereference disengaged `std::optional`, or flow off the end
  of a value-returning function. Exception-throwing checked APIs are not
  interchangeable with unchecked operations.
- **SAFE-019** — Shared mutable state MUST be synchronized or confined to one
  execution context. Ordinary unsynchronized conflicting accesses create
  data races and UB; `volatile`, cooperative cancellation and QObject
  thread affinity are not substitutes for C++ memory synchronization.
- **SAFE-020** — Agents MUST classify suspected UB precisely (language UB,
  library precondition violation, defined exception, implementation-defined
  behavior, Qt contract violation or performance issue), document the trigger,
  apply the smallest justified repair and verify relevant negative cases.
  Passing sanitizer tests MUST NOT be reported as proof of no UB.

## 11B. C++20/23/26 Feature Adoption Rules

The feature guide `docs/agent/CPP20_26_FEATURES.md` explains preferred
and avoided uses across language, ranges, containers, numeric facilities,
structured errors, coroutines, diagnostics, and concurrency.

- **FEAT-001** — Newer library/language features MUST match the actual
  target's compiler, STL, language level and feature-test/compile probe.
  C++26 source mode does not guarantee C++26 library implementation.
- **FEAT-002** — Container/range selection MUST account for ownership,
  capacity, iterator/reference invalidation, complexity and lifetime.
  `std::inplace_vector` is bounded and `std::function_ref` is non-owning.
- **FEAT-003** — Interop, serialization and diagnostics MUST preserve
  representation, allocator/deleter, error and privacy boundaries.
  New facilities do not automatically perform these checks.
- **FEAT-004** — New optimization-oriented tools, SIMD, containers or
  algorithms SHOULD be selected by maintainability and workload evidence;
  speculative adoption or unmeasured speed/space claims are forbidden.
- **FEAT-005** — Removed/deprecated language and standard-library facilities
  MUST NOT be introduced into new project-owned code. Audit touched legacy
  code against the selected language revision and
  `docs/agent/COMPATIBILITY_AND_MIGRATION.md`. Distinguish deprecated,
  removed, changed, undeprecated and merely discouraged facilities; preserve
  required compatibility boundaries and verify semantic replacements.
- **FEAT-006** — The C++26 ISO DIS ballot was reported disapproved in
  October 2026; WG21 approved a revised draft for a new DIS ballot in
  November 2026, retaining Contracts with an always-enforced option.
  This repository MAY retain its working C++26 reference
  toolchain, but MUST NOT describe the draft as a published ISO standard.
  Agents MUST NOT introduce C++26 Contracts (`pre`, `post`,
  `contract_assert`, `<contracts>`) into production code or public
  APIs by default while standardization remains unresolved. An explicitly
  human-approved experiment MAY use isolated, opt-in Contracts only with
  verified compiler/version/flags and evaluation semantics, a portable
  fallback, and tests with checks enabled and disabled. Existing
  unrelated C++26 use MUST NOT be downgraded solely because of the
  ballot. SAFE-010 unconditional runtime validation remains mandatory.
- **FEAT-007** — For each relevant C++ change, evaluate the modern language
  decision matrix in `docs/agent/MODERN_LANGUAGE.md`. Prefer the simpler
  supported facility when its semantic contract fits; do not perpetuate
  legacy idioms merely from habit or mechanically insert newer syntax.
- **FEAT-008** — Use constraints, constant evaluation, structural comparison,
  decomposition and range facilities when they materially improve correctness,
  clarity or compile-time checking. Preserve domain semantics, ownership,
  overload behavior and error handling; prove relevant negative cases.
- **FEAT-009** — Keep TU-local entities out of non-local exposures, especially
  importable module interfaces. Use scoped aliases, deliberate using
  declarations, truthful exception specifications and precise attributes.
  Restrict preprocessing to actual translation/build boundaries; use
  typed language facilities for logic and feature-test/probe for support.
- **FEAT-010** — C++26 reflection, splicing, expansion statements, pack
  indexing and other newer compile-time facilities SHOULD replace repetitive
  metaprogramming only if the target implements the required semantics and
  the change improves maintainability. Require feature-specific probes,
  portable alternatives where needed and compile-time positive/negative
  evidence; Contracts additionally follow FEAT-006.
- **FEAT-011** — For modernization reviews, consult the edition-specific
  compatibility annexes, Annex D and current feature/support references.
  Record the standard revision, paper/section, status, semantic difference,
  affected source, replacement and test evidence. Recheck newly adopted
  draft features instead of treating a moving working draft as ISO-final.
  Do not claim a whole-codebase migration or exhaustive reference audit
  from a partial scan.
- **FEAT-012** — Use explicitly deleted functions to prohibit operations,
  conversions or special members when the prohibition is part of the type
  contract. Delete on the first declaration (subject to standard exceptions);
  account for overload resolution and implicit special-member generation.
  Prefer Rule of Zero otherwise. C++26 deletion reasons require a probe.
- **FEAT-013** — Select I/O by actual transport and ownership: use modern
  formatted output per SYN-023, RAII file streams or bounded byte I/O,
  spanstream for appropriate fixed buffers and osyncstream for cooperating
  stream writers. Check stream state, short reads/writes, size limits,
  encoding, failure and concurrency; flushing is not durability.
- **FEAT-014** — Use typed `std::chrono` durations, time points and calendar
  types rather than undocumented integer time units. Use steady_clock for
  elapsed time/deadlines and system_clock/sys_time for wall-clock instants.
  Validate calendar dates, timezone/DST ambiguity and conversion ranges;
  preserve explicit timezone and calendar policy at product boundaries.
- **FEAT-015** — Select string literals, raw literals and owning/borrowed
  string types by encoding and lifetime. Preserve embedded NULs with explicit
  lengths; never modify literal storage, assume address identity, confuse
  UTF code units with characters, or treat raw strings as sanitization.
- **FEAT-016** — Use source_location or bounded, opt-in stacktrace diagnostics
  at appropriate failure boundaries. Probe stacktrace library/link support;
  treat missing frames/symbols as normal, redact sensitive metadata and
  avoid capture/symbolization on hot paths or async-signal-unsafe contexts.
- **FEAT-017** — Assembly and ISA-specific code MUST remain in isolated
  platform/toolchain boundaries, after portable algorithms, auto-vectorization,
  standard facilities and intrinsics have been evaluated. Require documented
  necessity, ABI/register/memory constraints, feature dispatch, portable
  fallback where supported, and correctness plus performance evidence when
  optimization is the motivation. asm volatile is not a C++ synchronization
  primitive.

See `docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md` for FEAT-012–FEAT-017
and the related module and attribute rules.

---

## 11C. Core Guidelines And Performance Engineering

The C++ Core Guidelines are an engineering authority, not an ISO language
specification. Apply relevant guidance to every C++ design, implementation,
refactor and review; do not mechanically apply every rule to every file.

- **CORE-001** — For every C++ task, MUST use the applicability map in
  `docs/agent/CORE_GUIDELINES.md` and consult relevant upstream rules and
  routed guides. Assess the changed surface for applicable rules, not just
  syntax. Preserve repository policy, actual language/toolchain semantics,
  external ABI contracts, and documented human-approved exceptions.
- **CORE-002** — When guidance is inapplicable, conflicting, incomplete or
  superseded by newer language facilities, MUST resolve the specific issue
  against the local contract and authoritative language/library semantics.
  Record material deviations, rule IDs, rationale, risk and verification.
  Do not claim blanket compliance or introduce GSL/dependencies automatically.
- **CORE-003** — Review MUST use available compiler diagnostics, relevant
  static analysis (including applicable `cppcoreguidelines-*` checks where
  supported), tests and sanitizer evidence proportional to risk. Tool coverage
  is partial; do not silence findings indiscriminately or claim proof of safety.

- **PERF-001** — Every C++ change MUST consider algorithmic time/space
  complexity, expected input sizes, copies, allocations, ownership,
  data access and I/O/synchronization costs relevant to the change.
  Prefer clear, efficient defaults and designs that permit later optimization.
- **PERF-002** — Optimize a demonstrated bottleneck or explicit performance
  requirement, not speculative micro-optimizations. Establish a baseline,
  relevant workload and measurable target before intrusive optimization.
- **PERF-003** — Performance claims MUST have reproducible measurements on
  relevant optimized builds with comparable settings, inputs and environments.
  Report actual metrics, variability, costs and limitations; otherwise label
  the claim `NOT VERIFIED`. Complexity reasoning is not a measured speedup.
- **PERF-004** — Choose algorithms and containers by required semantics,
  complexity, access patterns, data size, invalidation and memory costs.
  Avoid redundant traversals, copies, allocations and indirections when
  eliminating them preserves semantics and clarity; do not assume one
  container, reference, move or emplacement strategy is universally faster.
- **PERF-005** — Prefer useful type information and compile-time work where
  semantics permit; consider compile time, binary size and portability.
  Keep hot data compact and access predictable when justified. Do not alter
  ABI/layout, aliasing, alignment or object lifetime for speculative speed.
- **PERF-006** — Critical paths MUST respect established latency, memory,
  allocation and blocking budgets. Consider batching, bounded queues,
  contention, false sharing, context switches and cancellation where relevant;
  avoid allocation or blocking on paths that explicitly prohibit them.
- **PERF-007** — Intrusive optimization (SIMD, custom allocators, pooling,
  lock-free code, branch hints, forced inlining, LTO/PGO, ISA or math flags)
  requires workload evidence, verified support, correctness and portability
  review, and a justified fallback or target restriction. Never weaken
  validation, synchronization, numerical contracts or safety to gain speed.
- **PERF-008** — Optimization changes MUST preserve observable behavior,
  verify relevant boundary/failure cases and compare before/after results.
  Add a reproducible regression workload when practical; use stable budgets
  and avoid flaky timing assertions in ordinary unit tests.

### Extreme Performance Engineering

Performance is an architectural concern, not an excuse to violate correctness.
For performance-sensitive work, agents MUST assess applicable rules below;
techniques are conditional on the workload, not mandatory implementations.

- **PERF-009** — Data-oriented architecture: Evaluate AoS, SoA, AoSoA, hot/cold splitting and dense or indexed storage according to actual access patterns; preserve ownership, alignment and ABI.
- **PERF-010** — Minimum work: Eliminate redundant work before tuning instructions: repeated parsing, sorting, traversal, recomputation and avoidable materialization. Consider incremental updates, lazy evaluation, caching and early exits.
- **PERF-011** — Algorithm and representation: Compare asymptotic, amortized and worst-case cost and actual input distributions before choosing algorithms or containers.
- **PERF-012** — Cache and data movement: Minimize unnecessary traffic, pointer chasing and working-set size; consider traversal order, tiling, fusion, reuse and hot/cold splitting.
- **PERF-013** — Allocation architecture: Evaluate allocation count, size distribution and lifetime; consider reserve, small buffers, pools, slabs, arenas, bump allocation and standard polymorphic memory resources.
- **PERF-014** — Compile-time specialization: Move suitable invariant computation and type-based decisions to compile time; consider constexpr, consteval, constrained templates and if constexpr.
- **PERF-015** — Zero-overhead abstractions: Evaluate dispatch, indirection, allocation and temporary objects in critical paths; prefer abstractions that permit useful optimization without weakening contracts.
- **PERF-016** — Zero-copy pipelines: Avoid unnecessary copies using explicit ownership transfer, borrowing, views, copy elision, scatter/gather and shared buffers when valid.
- **PERF-017** — Hot-path prioritization: Use measured execution frequency and cost to prioritize critical paths and distinguish local improvements from end-to-end impact.
- **PERF-018** — Vectorization: Investigate compiler auto-vectorization first; consider portable SIMD, then ISA-specific intrinsics or assembly only when justified.
- **PERF-019** — Microarchitecture: Evaluate branch prediction, dependency chains, instruction-level and memory-level parallelism, loop transformations and execution resource pressure.
- **PERF-020** — Concurrency and coherence: Design around ownership, bounded parallelism, contention and cache coherence; consider sharding, batching, work stealing, SPSC/MPSC queues and false sharing.
- **PERF-021** — Hardware and topology: Evaluate ISA, cache geometry, heterogeneous cores, SMT, NUMA placement, affinity and memory topology for actual deployment targets.
- **PERF-022** — Compiler and binary optimization: Compare supported optimization levels, target tuning, LTO/ThinLTO, representative PGO and post-link optimization such as BOLT on supported targets.
- **PERF-023** — Performance counters: Use appropriate profiling and PMU evidence for substantial CPU-bound optimization when available; distinguish frontend, backend, memory, synchronization and I/O limits.
- **PERF-024** — Regression budgets: Define workload-specific performance budgets and regression gates for critical paths; preserve latency, throughput, memory, allocation and other relevant metrics.
- **PERF-025** — Safety and correctness: Never trade defined behavior, lifetime, bounds, synchronization, security checks or required numerical semantics for performance.
- **PERF-026** — Hardware ceilings: For critical kernels estimate applicable empirical or theoretical ceilings and identify distance to the bottleneck limit; do not claim universal optimality.
- **PERF-027** — Scientific benchmarking: Require equivalent semantics and representative optimized baseline/candidate workloads before asserting speedups; retain reproducible commands and raw or summarized samples.
- **PERF-028** — Kernel and asynchronous I/O: Evaluate syscall batching, event-driven I/O, scatter/gather, memory mapping, network round trips, OS scheduling and specialized kernel interfaces when relevant.
- **PERF-029** — GPU and heterogeneous compute: Consider accelerators only when workload parallelism and data reuse justify offload; account for transfers, synchronization, dispatch and device memory.
- **PERF-030** — Energy efficiency: Evaluate energy per unit of useful work, power and thermal limits where product requirements or workload warrant it.
- **PERF-031** — Startup and binary footprint: Evaluate initialization, loading, dependency cost, code layout and instruction-cache pressure where startup or footprint matters.
- **PERF-032** — Real-time and tail latency: Honor explicit real-time deadlines and jitter/tail budgets; distinguish hard guarantees from statistical observations.
- **PERF-033** — Serialization and numerical contracts: Evaluate compact representations, parsing, serialization, precision and numerical stability as part of the complete data pipeline.
- **PERF-034** — Dependency and build cost: Audit dependencies, compilation scalability and link-time/resource costs where relevant; avoid unnecessary libraries, instantiation and rebuild work.
- **PERF-035** — Continuous optimization and portability: For explicit performance work iterate baseline, profile, hypothesis, scoped change, correctness verification and comparable measurements until the target is met, gains saturate or a stated resource/verification constraint is reached.

Read `docs/agent/PERFORMANCE.md` for performance-sensitive work, explicit
optimization or regression investigation. Ordinary changes apply the
lightweight PERF-001 review without requiring a benchmark for every edit.

---

## 12. Platform Boundary Rules

- **PLT-001** — Platform macros MAY appear only at platform boundaries.
- **PLT-002** — Business and domain logic MUST NOT contain scattered platform
  conditionals.
- **PLT-003** — Each supported platform SHOULD have a separate implementation
  unit behind a stable module declaration.
- **PLT-004** — OS handles and C APIs MUST be wrapped behind small RAII-safe
  adapters.
- **PLT-005** — Unsupported platforms MUST fail explicitly, not silently select
  unrelated behavior.

### Application Icon And Branding Rules

- **APP-001** — Product names, canonical marks, platform compositions, and
  in-application brand marks MUST come from human-approved sources. Agents MUST
  NOT invent, redraw, recolor, crop, plate, or mask branding without explicit
  authorization.
- **APP-002** — Canonical source artwork, Apple-specific compositions, non-Apple
  compositions, generated platform artifacts, and in-application marks MUST have
  explicit ownership and MUST NOT be treated as one interchangeable bitmap.
- **APP-003** — Native icon resources MUST remain at explicit platform and
  packaging boundaries. CMake, manifests, resource scripts, asset catalogs,
  desktop entries, and installers MUST reference them target-locally and must not
  leak packaging concerns into domain or application modules.
- **APP-004** — Apple icon assets MUST use the selected Apple asset-catalog,
  layered-icon, or bundle-resource workflow without unintended double masking,
  duplicate plates, or hand-edited generated project files.
- **APP-005** — Android launcher icons MUST use adaptive foreground/background
  layers when supported. Critical content MUST remain inside the platform safe
  zone, the foreground MUST NOT contain a pre-applied launcher mask or shadow,
  and themed/monochrome support MUST be supplied when claimed.
- **APP-006** — Windows and Linux deliverables MUST use their native artifact
  families: a multi-representation Windows icon or package asset set, and a
  stable Linux icon name whose hicolor installation matches its desktop entry.
- **APP-007** — A brand mark rendered inside the application MUST be treated as
  a UI asset with deliberate source size, opacity, scaling, contrast, and
  high-DPI behavior. Launcher or store artwork MUST NOT be reused blindly as a
  small interface glyph.
- **APP-008** — Icon generation MUST be deterministic, idempotent, and derived
  from immutable approved masters. Generated artifacts MUST NOT be hand-edited
  without updating the generator and verification contract.
- **APP-009** — Static verification MUST validate required dimensions, container
  representations, resource references, manifest/catalog metadata, alpha policy,
  and installed icon-name consistency for every enabled platform.
- **APP-010** — Application icon work MUST be visually verified from the actual
  packaged product in representative system contexts and masks. Source images or
  generated file lists alone are not visual evidence.
- **APP-011** — Before changing approved artwork to address a stale appearance,
  agents MUST verify package bytes and resource references and rule out launcher,
  shell, installer, or previous-install caching.
- **APP-012** — Every requested icon surface MUST be reported separately as
  `PASS`, `FAIL`, or `NOT VERIFIED`. Missing SDKs, devices, package formats,
  stores, launchers, or desktop environments MUST NOT inherit success from
  another platform.

See `docs/agent/APP_ICONS_AND_BRANDING.md`.

See `docs/agent/PLATFORM_BOUNDARIES.md`.

---

## 13. Qt Quick UI Rules

These rules apply when a derived project requires a Qt graphical interface or
when `GUI-015` selects one for an otherwise unspecified user-facing interactive
application. They do not add Qt as a dependency of this executable knowledge
reference.

- **GUI-001** — New Qt graphical interfaces MUST use Qt 6, Qt Quick, QML, and
  Qt Quick Controls. Qt Widgets is not the default UI technology.
- **GUI-002** — New use of Qt Widgets is forbidden unless the user explicitly
  requests it or an existing compatibility boundary requires it; the exception
  MUST be documented.
- **GUI-003** — Domain and application behavior MUST remain in C++ modules and
  MUST NOT depend on QML or visual controls.
- **GUI-004** — QML MUST own presentation, layout, animation, and interaction;
  business rules, validation, persistence, and authoritative state MUST NOT be
  implemented in QML JavaScript.
- **GUI-005** — The QML/C++ boundary MUST expose a small presentation contract
  through typed properties, invokable operations, signals, and purpose-built
  models or view models.
- **GUI-006** — Qt meta-object or MOC compatibility headers MAY use `.hpp` only
  as an isolated adapter under `MOD-007`; they MUST NOT become domain headers.
- **GUI-007** — Before implementation, an agent MUST define user flows, screen
  states, reusable components, design tokens, and failure/empty/loading states.
- **GUI-008** — Layouts MUST be responsive and adaptive; hard-coded positioning
  for a single window size is forbidden unless the interface is intentionally
  fixed and that constraint is documented.
- **GUI-009** — Interactive controls MUST support keyboard navigation, visible
  focus, accessible names, and sufficient contrast.
- **GUI-010** — User-visible text MUST be translation-ready; colors, spacing,
  typography, and motion SHOULD come from reusable design tokens.
- **GUI-011** — Long-running work MUST NOT block the GUI thread; cancellation,
  progress, failure, and lifetime MUST be modeled explicitly.
- **GUI-012** — QML modules MUST be registered with `qt_add_qml_module` and
  targets MUST link only the required Qt Quick components.
- **GUI-013** — Qt UI changes MUST test C++ presentation behavior and SHOULD add
  QML interaction tests, linting, or smoke coverage where the toolchain permits.
- **GUI-014** — QObject parent ownership, QML engine ownership, and RAII
  ownership MUST be deliberate and MUST NOT produce ambiguous lifetime.
- **GUI-015** — For a user-facing interactive application, when the interface
  type is unspecified and the context does not clearly identify a CLI tool,
  service, library, daemon, or other headless product, an agent MUST NOT deliver
  a CLI-only application. The primary interface MUST use Qt 6, Qt Quick, QML,
  and Qt Quick Controls.
- **GUI-016** — A CLI MAY be provided as a secondary adapter for automation,
  testing, or headless use. It MUST depend on the same application and domain
  modules as the graphical interface and MUST NOT duplicate business logic or
  replace the required primary interface.
- **GUI-017** — A new or redesigned interface MUST define a product-specific
  visual and interaction direction grounded in the audience, primary tasks,
  information hierarchy, affordances, feedback, error prevention, and recovery.
  Agents MUST NOT reuse a generic repetitive screen recipe or copy reference
  visuals without adapting them to the product.
- **GUI-018** — New Qt Quick repositories MUST place QML and visual assets under
  a top-level `ui/` boundary. Pages, reusable components, theme tokens, and
  assets SHOULD use responsibility-based subdirectories when they exist; a
  top-level `qml/` dumping directory is not the preferred project structure.
- **GUI-019** — When a QML module contains files in extra directories, projects
  that support Qt policy `QTP0004` MUST select its `NEW` behavior before
  `qt_add_qml_module`. The policy check MUST remain compatible with the declared
  minimum Qt version. Missing generated `.qmltypes` after a failed CMake
  Generate step is a cascading symptom, not an independent root cause.
- **GUI-020** — Every project-owned header referenced by Qt-generated QML type
  registration code MUST be reachable through a target-local include directory.
  A `QML_ELEMENT` adapter stored under `src/presentation/` MUST add that
  directory to the QML target; agents MUST NOT edit generated
  `*_qmltyperegistrations.cpp` files or move adapters into the repository root
  merely to satisfy generated includes.
- **GUI-021** — A QObject exposed as a QML-creatable type MUST NOT be `final`.
  Qt's generated registration wrapper derives from such a type. A presentation
  adapter MAY be `final` only when QML does not construct it and its explicit
  registration and ownership strategy does not require subclassing.
- **GUI-022** — A requested or default Qt graphical deliverable MUST complete at
  least one clean Qt-enabled configure and full build before it is described as
  complete. The build MUST compile generated MOC, QML type-registration,
  resource, and QML cache sources and link the graphical executable. A core-only
  or GUI-disabled build is partial evidence and MUST NOT validate the GUI.
- **GUI-023** — Before implementing a screen, agents MUST define a layout
  contract: outer content bounds, columns, alignment lines, margins, gutters,
  spacing scale, repeated-control metrics, minimum and maximum content widths,
  and each region's grow, shrink, wrap, or overflow behavior. Coincidental
  alignment from unrelated hard-coded values is not acceptable.
- **GUI-024** — Repeated controls and parallel regions MUST preserve deliberate
  edge, center, baseline, size, and gap relationships. Header actions, content
  edges, grids, displays, footers, and adjacent panels MUST share documented
  alignment anchors or have an explicit reason not to.
- **GUI-025** — Responsive design MUST define compact, standard, and wide
  compositions. Expanding a window MUST NOT merely stretch containers while
  leaving task controls pinned to one edge, producing accidental dead space, or
  separating related content. Use bounded task widths, centering, reflow, or
  deliberate redistribution according to the product hierarchy.
- **GUI-026** — A graphical deliverable MUST pass a visual-detail review from
  rendered screenshots at representative minimum, standard, and wide sizes and
  in relevant appearance and content states. The review MUST inspect clipping,
  overlap, truncation, alignment, baselines, spacing rhythm, optical centering,
  contrast, focus, hit targets, and unintended empty space. Code inspection or
  successful compilation alone cannot justify a polished or final UI claim.
- **GUI-027** — Every QML type, property, signal, method, enum, attached
  property, and import MUST exist on the exact instantiated type in the
  project's declared minimum Qt version. Agents MUST NOT infer API availability
  from a visually similar type or from a newer Qt release. The complete QML
  module MUST pass `qmllint` and runtime component creation before delivery.
- **GUI-028** — A Qt Quick Controls styling strategy MUST be explicit and
  consistent. A project that replaces `background`, `contentItem`, `indicator`,
  delegates, or popups MUST select a customizable style such as Basic, Fusion,
  Imagine, Material, or Universal before any Controls QML is loaded. A project
  that intentionally uses a native style MUST keep to that style's supported
  customization surface. Platform-default style selection is not an acceptable
  hidden dependency for custom controls.
- **GUI-029** — QML geometry MUST have one acyclic ownership direction.
  `implicitWidth` or `implicitHeight` MUST NOT depend on a parent viewport's
  available size when that viewport derives its own implicit or content size
  from the child. Scrollable editors, popups, delegates, and layouts MUST define
  which object owns viewport size and which owns content size, and runtime
  binding-loop warnings are release-blocking defects.
- **GUI-030** — Control geometry MUST be content-safe. Primary and destructive
  action labels MUST remain fully readable in the reference locale; translated
  text MUST reflow, grow, or use an explicitly reviewed alternate label rather
  than accidental elision. Popup delegates, bilingual or RTL rows, icons,
  indicators, focus rings, and hit targets MUST remain contained and aligned at
  supported sizes. Fixed widths require evidence against realistic longest
  content.
- **GUI-031** — Typography MUST be portable and intentional. A font family MAY
  be named only when it is bundled with a documented license or verified on
  every supported platform with a fallback. Otherwise use Qt/system-resolved
  fonts and style hints. Missing-font substitutions, inconsistent metrics, and
  avoidable font-alias warnings MUST be fixed before delivery.
- **GUI-032** — Qt UI verification MUST be warning-clean for project-owned QML.
  Strict QML lint and a deterministic runtime smoke or interaction test MUST
  fail on component-load errors, unsupported control customization, binding
  loops, invalid properties, missing project fonts, and other project-caused Qt
  warnings. The smoke path MUST reach an explicit ready state and exercise the
  primary flow; merely starting the event loop for a fixed delay is
  insufficient.
- **GUI-033** — Generated Qt Quick projects MUST give every project QML source
  a deterministic `QT_RESOURCE_ALIAS` before `qt_add_qml_module`. The preferred
  shape is a source-relative `ui/...` path whose alias removes only the
  architectural `ui/` boundary while preserving logical directories such as
  `pages/`, `components/`, and `theme/`. `Main.qml` MUST remain at the QML
  module resource root so `loadFromModule(uri, "Main")` resolves it.

See `docs/agent/QT_QUICK_UI.md`.

---

## 14. CMake And Toolchain Rules

Primary path:

```text
Clang 22+ or GCC 15+
CMake 3.30+
Ninja 1.11+
C++26
project-owned C++ modules
standard-library headers in global module fragments
```

- **BLD-001** — Use target-based modern CMake.
- **BLD-002** — New module interfaces MUST be declared through
  `target_sources(... FILE_SET CXX_MODULES ...)`.
- **BLD-003** — Use target-local compile features, definitions, include paths,
  and options; do not mutate global compiler flags casually.
- **BLD-004** — `CXX_SCAN_FOR_MODULES` MUST be enabled for targets that produce
  or consume project-owned modules. `CMAKE_CXX_MODULE_STD` is not part of the
  supported build path.
- **BLD-005** — Default projects MUST NOT configure standard-library modules
  or legacy experimental UUID gates. For approved CMake 4.5+ projects, module
  scanning can support `import std;`, and a verified
  `CMAKE_CXX_STDLIB_MODULES_JSON` override MAY aid compiler discovery.
  Legacy `CMAKE_CXX_COMPILER_IMPORT_STD` is not a 4.5 capability probe.
- **BLD-006** — Compiler, CMake, generator, selected language standard, and
  project-module dependency scanning form one compatibility unit and MUST be
  diagnosed together.
- **BLD-007** — Unsupported toolchains MUST fail at configure time with the
  observed values and a useful remediation direction.
- **BLD-008** — Agents MUST NOT silently downgrade the language standard or
  project-owned module architecture to obtain a green build. Standard-library
  headers in a global module fragment are the primary architecture, not a
  downgrade or fallback.
- **BLD-009** — Import-std UUID gates, vendor metadata repair, and automatic
  header/import mode switches are forbidden. The default generated project
  MUST retain one deterministic header path; a separately approved CMake 4.5+
  project MAY choose one fully verified import-std path.
- **BLD-010** — CMake 3.30+ with Ninja can build project-owned modules using
  standard headers without stdlib metadata. The optional `import std;` path
  requires CMake 4.5+, a supported Ninja/stdlib/compiler combination, and
  separate configure/build/test evidence.
- **BLD-011** — Default header-based builds MUST NOT inspect standard-library
  module metadata. A verified CMake 4.5+ import-std project MAY provide the
  compiler's valid metadata path if discovery fails; it MUST NOT rewrite
  vendor-supplied metadata.
- **BLD-012** — A newer compiler major version is not automatically supported.
  Each compiler/CMake/generator combination MUST pass configure, build, and
  tests before becoming a supported project-module toolchain.
- **BLD-013** — Each project MUST choose one standard-library strategy:
  minimal standard headers by default, or an explicitly approved and tested
  CMake 4.5+ import-std path. Silent mode-switching build options and compile
  definitions remain forbidden.
- **BLD-014** — Generated Qt Quick/C++ projects MUST begin from
  `docs/agent/PROJECT_CMAKE_BASELINE.md`. The baseline MUST register `.cppm`
  files through `FILE_SET CXX_MODULES`, enable target-local module scanning,
  use standard headers, guard required Qt policies, and expose nested
  presentation headers to generated QML registration code.
- **BLD-015** — Generated Qt Quick projects MUST copy and run the baseline's
  deterministic presentation preflight against every project-owned QML
  registration header. A `QML_ELEMENT` type declared `final` MUST fail during
  configure with a causal diagnostic. The preflight supplements and MUST NOT
  replace the full Qt build required by `GUI-022`.
- **BLD-016** — Generated Qt Quick projects that customize Controls MUST select
  one supported customizable style in the composition root before loading QML,
  and MUST use that same effective style for application runs, QML tests, lint
  setup, screenshots, and smoke verification. The selected style and minimum Qt
  version are build-and-test inputs, not undocumented workstation defaults.
- **BLD-017** — Generated Qt Quick projects MUST place QML module artifacts and
  runtime executables under distinct configured output roots. A normal
  executable target and QML URI with the same approved name MUST remain valid.
  Strict QML lint MUST import the actual configured QML output root and use
  only options supported by the declared minimum Qt version.

Do not use `std::views::enumerate` in portable examples unless the active
standard library has been verified to provide it.

See `docs/agent/CMAKE_AND_TOOLCHAINS.md`.

---

## 15. Testing And Verification Rules

- **TST-001** — Every behavior change MUST have relevant automated coverage
  when practical.
- **TST-002** — Tests SHOULD exercise public behavior rather than private
  implementation details.
- **TST-003** — Recoverable failures, invalid input, boundary values, and
  ownership behavior MUST be tested when introduced.
- **TST-004** — Tests MUST be deterministic and independent of external network
  or mutable global state unless explicitly classified as integration tests.
- **TST-005** — Temporary resources MUST use RAII cleanup.
- **TST-006** — A test command that discovers zero tests MUST NOT be reported as
  a successful test run.
- **TST-007** — Verification depth MUST cover every claimed product surface.
  For a Qt application this includes domain/application behavior, presentation
  behavior, QML creation or interaction smoke coverage, and the complete Qt
  integration build; a headless unit-test target alone is insufficient.
- **TST-008** — Critical responsive and geometry invariants SHOULD have
  deterministic QML tests where practical, including parent containment,
  non-overlap, breakpoint selection, repeated-control sizing, and primary
  alignment anchors. Automated geometry checks supplement rather than replace
  rendered visual review.
- **TST-009** — Qt Quick projects MUST run strict QML lint with a zero
  project-warning budget and a warning-fatal runtime test under the selected
  Controls style. Tests MUST cover component creation plus enough interaction
  and representative content to instantiate lazy popups, dialogs, delegates,
  scrollable editors, and other primary-path components.
- **TST-010** — The generated Qt Quick baseline MUST have an integration
  fixture whose executable target and QML URI share the same name. When Qt is
  available it MUST clean-configure, fully build and link, run strict module
  lint, load `Main` through `loadFromModule`, run a warning-fatal readiness
  smoke, and verify distinct runtime and QML output paths. Without Qt the GUI
  fixture is `NOT VERIFIED`, not a core-test success.
- **VER-001** — Configure, build, and test are separate results and MUST be
  reported separately.
- **VER-002** — Agents MUST stop a command chain after configure failure; later
  missing-build and zero-test messages are cascading symptoms.
- **VER-003** — Exact commands and exact pass/fail counts MUST be reported.
- **VER-004** — Warnings introduced by the change MUST be resolved.
- **VER-005** — Upstream experimental warnings MAY remain only when identified
  accurately and not caused by project code.
- **VER-006** — `git diff --check` and final-diff inspection are required before
  completion.
- **VER-007** — Documentation and agent-rule changes MUST run the knowledge
  contract test in addition to the normal build and tests.
- **VER-008** — Verification claims MUST match the exact configured feature set
  and targets that ran. Disabled, dependency-skipped, unavailable, or unbuilt
  deliverables MUST be reported as `NOT VERIFIED`, never inferred from another
  target's success.
- **VER-009** — Before delivering a generated project archive or calling it
  ready, an agent MUST use a clean build tree to configure all requested default
  features, build the full default target, run all discovered tests with zero
  tests treated as an error, and run applicable product smoke checks. If the
  required SDK or runtime is unavailable, the artifact MAY be labeled a draft
  but MUST NOT be presented as a verified final deliverable.
- **VER-010** — Final Qt verification MUST record the exact viewport sizes,
  appearance modes, content states, screenshots, and interaction paths that
  were visually inspected. Any unreviewed required state is `NOT VERIFIED`.
- **VER-011** — Final Qt evidence MUST name the minimum Qt version, effective
  Controls style, strict `qmllint` command and warning count, runtime smoke or
  interaction command, and project-owned Qt/QML warning count. A clean compile
  with runtime warnings is not a clean Qt verification result.
- **VER-012** — Generated Qt project verification MUST record the actual runtime
  target path, QML output root, module `qmldir`, and `.qmltypes` path after the
  final link. Successful module scanning, MOC, RCC, registration, or QML cache
  generation before a failed final link is not a successful GUI build.
- **VER-013** — Every change MUST be classified as verification level `V0`
  through `V4` before final verification. The level is determined by the
  changed surface and claim scope, not by agent preference.
- **VER-014** — Production C++ changes MUST compile the smallest affected
  production target. Qt/QML changes MUST build the affected Qt target when QML
  compilation/resource integration is part of that target, then run applicable
  lint and smoke checks. A user prohibition or unavailable toolchain changes the
  result to `NOT VERIFIED`; it does not create inferred success.
- **VER-015** — After a failure, rerun from the earliest verification stage
  invalidated by the fix. Source-only fixes do not require repeated configure;
  test-only fixes do not require a clean rebuild; CMake/toolchain fixes do.
- **VER-016** — Clean full verification is mandatory for `V4`, and for `V3`
  changes when build-system or toolchain state is invalidated. Routine `V1` and
  `V2` work MUST NOT clean-configure or rebuild unrelated targets by default.
- **VER-017** — A compatible configured build tree SHOULD be reused for `V1`
  and `V2`. If no compatible tree exists, configure once with the minimum
  feature set required to build the affected production surface.
- **VER-018** — Required verification skipped by explicit user instruction,
  missing SDK/runtime, unavailable platform, or environment restrictions MUST be
  reported as `NOT VERIFIED` at that layer and in every claim that depends on it.

Verification levels:

| Level | Typical change | Required final gate |
|---|---|---|
| `V0` | Documentation, comments, non-executable policy/metadata | Relevant contract checks + final diff; no build unless executable behavior changed |
| `V1` | Local QML/presentation/resource change without C++/CMake topology changes | Affected Qt target when applicable + relevant lint/smoke + visual evidence for visual claims |
| `V2` | Ordinary target-local C++ behavior or bug fix | Affected production target + directly relevant tests/smoke |
| `V3` | CMake, module graph, public API, dependency, Qt registration/resource topology, platform boundary | Configure as required + all affected production surfaces + relevant integration tests |
| `V4` | Release, final archive, major milestone, toolchain qualification, explicit full verification | Clean configure + full default build + all tests + applicable lint/smoke/visual gates |

The default implementation loop is incremental. The `V4` final gate retains the
strict full-build workflow:

```bash
cmake -S . -B build/verify -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/verify --parallel --target all
ctest --test-dir build/verify --output-on-failure --no-tests=error
```

See `docs/agent/TESTING_AND_VERIFICATION.md`.

---

## 16. Documentation And Knowledge Rules

- **DOC-001** — Source comments and repository technical documentation MUST be
  written in English.
- **DOC-002** — Documentation MUST explain decisions, boundaries, and failure
  modes rather than restating syntax.
- **DOC-003** — Good and bad examples MUST be labeled unambiguously.
- **DOC-004** — Bad examples MUST NOT be added as normal build inputs.
- **DOC-005** — Architecture diagrams MUST match the current dependency graph.
- **DOC-006** — A rule should be short, testable, general, and owned by one
  canonical location.
- **DOC-007** — Task guides MAY elaborate a rule but MUST NOT redefine it.
- **DOC-008** — Canonical guides and general-purpose examples MUST use
  domain-neutral placeholder names unless a concrete domain is the behavior
  being taught. Scenario-specific evals MAY use concrete domains.

---

## 17. Security And Tool Rules

- **SEC-001** — Secrets, tokens, private endpoints, and machine-specific paths
  MUST NOT be committed.
- **SEC-002** — Local active MCP configuration belongs in `.mcp.json` and MUST
  remain ignored.
- **SEC-003** — Prefer the smallest useful permission set: read-only context,
  local git, remote read access, build/test tools, then write capability only
  with explicit intent.
- **SEC-004** — Deployment, payment, production database, destructive, or broad
  write tools require explicit user authorization.
- **SEC-005** — Destructive operations require exact targets and prior
  read-only resolution.
- **SEC-006** — External dependencies require a strong reason and a documented
  ownership/update strategy.

See `docs/MCP.md` for the MCP safety model.

---

## 18. Change, Commit, And Release Rules

- **CHG-001** — Commits MUST be cohesive and use precise imperative titles.
- **CHG-002** — Pull request summaries MUST state what changed, why, how it was
  tested, known limitations, and intentional exceptions.
- **CHG-003** — Tags, releases, deployments, and publishing require explicit
  human approval.
- **CHG-004** — Agents MUST NOT stage, commit, push, or open a pull request
  unless the user requested that workflow. An explicitly authorized persistent
  project delivery policy may cover routine incremental delivery without
  repeated confirmation; `execute` and `resume` alone do not grant it.
- **CHG-005** — Before any authorized commit, inspect repository-local Git
  identity, effective author and committer (`git var GIT_AUTHOR_IDENT`,
  `git var GIT_COMMITTER_IDENT`) and trusted project identity/history. Do not
  silently use root, host-derived, placeholder, unrelated or unapproved
  identities. If identity is absent or ambiguous, resolve it from trusted
  project configuration or explicit owner approval before committing. Set
  identity repository-locally when authorized; do not change global/system
  Git config. Verify actual commit metadata before push. Repair published
  identity only with explicit rewrite authorization, a checked remote head,
  and an exact force-with-lease; never overwrite concurrent commits.

Good commit titles:

```text
Add module-based version parser
Fix platform app data directory resolution
Define agent eval scenarios for module changes
```

Bad commit titles:

```text
Update code
Fix stuff
AI changes
```

---

## 19. Final Report Contract

Every completed implementation report MUST include:

- **REP-001** — Files changed.
- **REP-002** — What changed and why.
- **REP-003** — Exact configure/build commands and results for every stage
  required by the selected verification level; stages not required or not run
  MUST be identified instead of fabricated.
- **REP-004** — Exact test/lint/smoke commands, discovered test count when
  applicable, and results for every stage that ran.
- **REP-005** — Known limitations or unverified environments.
- **REP-006** — Any rule exception and its justification.
- **REP-007** — For reflected corrections, what was learned and why the new
  rule is general enough to keep.
- **REP-008** — Reports for multi-surface products MUST include a verification
  matrix that names each requested surface or deliverable, whether it was
  enabled, the exact target or test that exercised it, and its `PASS`, `FAIL`,
  or `NOT VERIFIED` result.
- **REP-009** — UI reports MUST list the visual acceptance matrix and any known
  alignment, overflow, density, typography, contrast, or responsive limitation;
  a generic statement such as "responsive and polished" is not evidence.
- **REP-010** — Qt UI reports MUST record the effective Controls style, Qt
  version, QML lint result, runtime warning result, and the interactions that
  instantiated popups, dialogs, delegates, editors, and other lazy components.
- **REP-011** — Every implementation report MUST name the selected verification
  level (`V0`–`V4`) and the reason that level matches the changed surface.
- **REP-012** — Skipped, prohibited, unavailable, or deferred verification
  stages MUST be listed explicitly with the resulting `NOT VERIFIED` scope.
- For a continuous mission, apply `EXE-008`: intermediate evidence is recorded
  at increment boundaries; a consolidated handoff is reserved for an actual
  termination condition.

Never report:

```text
It should work.
Probably fixed.
Tests should pass.
```

Report only observed evidence.

---

## 20. Forbidden Agent Behavior

Agents MUST NOT:

- Launch routine parallel subagents or reviewers when one bounded agent can
  complete the task.
- Continue repository exploration after ownership, scope, and verification path
  are known.
- Use web search as a substitute for repository-local evidence when current
  external facts are not required.
- Clean-configure and rebuild the entire project after every small source or QML
  edit when an incremental affected-surface gate is valid.
- Invent build, test, review, or tool results.
- Claim a performance improvement without representative measurements or
  remove correctness, validation or safety checks for speculative speed.
- Hide failures or present cascading errors as independent root causes.
- Replace modules with classic include architecture.
- Treat standard-library headers as permission to replace `.cppm`
  modules or create project-owned headers.
- Use `import std;` without explicit CMake 4.5+ toolchain verification,
  reintroduce experimental UUID gates, or rewrite vendor module metadata.
- Place standard-library headers inside a named module purview rather
  than its global module fragment.
- Add legacy project headers without a justified boundary.
- Add raw ownership, manual cleanup, or global mutable state casually.
- Scatter platform macros through domain logic.
- Reuse one precomposed application icon unchanged across Apple, Android,
  Windows, Linux, and in-application surfaces without a verified
  platform-composition contract.
- Put an Apple-style rounded composition or another pre-applied mask inside
  an Android adaptive foreground, or hide safe-zone defects with another
  circular or rounded plate.
- Call application icon work complete because source PNGs were generated
  while native targets, manifests, catalogs, installers, launchers, or
  packaged system contexts were not verified.
- Change public API names or unrelated subsystems without need.
- Perform broad formatting-only rewrites during functional work.
- Add non-English source comments.
- Introduce lowercase or snake_case enum-class enumerators.
- Introduce trailing-underscore or unprefixed private data members.
- Mechanically rewrite every function into trailing-return syntax when a
  leading return type is clearer.
- Use iostream insertion for ordinary formatted console output when
  `std::print` or `std::println` expresses the operation.
- Choose Qt Widgets for a new Qt UI without an explicit, documented exception.
- Silently reduce an unspecified user-facing interactive application to a
  CLI-only deliverable.
- Put authoritative domain or application behavior in QML JavaScript.
- Produce a generic repetitive UI without a product-specific hierarchy,
  interaction rationale, or verified UX states.
- Mark a QML-creatable QObject `final` while relying on Qt's generated type
  registration to construct it.
- Claim that a Qt application is complete because only its core library, CLI,
  or headless tests built while the graphical target was disabled or unbuilt.
- Deliver a generated project as final when any requested primary surface is
  `NOT VERIFIED` because its SDK, runtime, build target, or smoke test was not
  available.
- Claim a UI is polished or responsive without rendered inspection at minimum,
  standard, and wide sizes and representative content states.
- Accept accidental dead space, drifting alignment lines, clipped peripheral
  controls, inconsistent repeated metrics, or edge-pinned task content merely
  because the QML uses layout containers.
- Customize Qt Quick Controls while silently inheriting a native platform style
  that rejects custom `background`, `contentItem`, `indicator`, delegate, or
  popup implementations.
- Use a QML property because a similar visual type exposes it, without verifying
  the exact instantiated type and declared minimum Qt version.
- Accept QML binding loops, missing-font substitution, unsupported-style
  customization, component-load errors, clipped popup rows, or elided primary
  actions because the executable still opens.
- Treat a timer-only GUI launch as proof that lazy controls and the primary
  interaction path are warning-free.
- Create a top-level `qml/` dumping directory for a new Qt Quick repository
  instead of an explicit `ui/` boundary.
- Pass absolute project QML paths to `qt_add_qml_module` without an explicit,
  verified resource-alias contract, or leak the architectural `ui/` prefix
  into the runtime module namespace.
- Allow a URI-derived QML output directory and an executable output file to
  resolve to the same path; preserve approved target/URI names and separate
  their output roots instead of renaming the product as a workaround.
- Report QML scanning, MOC, RCC, type registration, or cache compilation as a
  successful Qt build when the final executable did not link.
- Edit generated QML type registration files or omit target-local include paths
  for nested `QML_ELEMENT` presentation adapters.
- Treat the executable example as permission to accumulate unrelated showcase
  features.
- Turn human corrections into noisy one-off rules; generalize only durable
  lessons.

---

## 21. Multi-Agent Compatibility

For Claude Code:

- `CLAUDE.md` MUST point to this file.
- `.claude/commands/` workflows MUST preserve verification requirements.

For Codex:

- Repository-local skills under `.agents/skills/` MUST route back to this file
  and the applicable task guides.
- Expected file layout and commands MUST be explicit.
- Routine tasks MUST preserve the single-agent default and adaptive verification
  contract instead of spawning parallel review/exploration workers.

For GitHub Copilot and other agents:

- Public APIs, rule identifiers, module names, and examples MUST remain
  unambiguous and searchable.

All agent-specific workflows are adapters. `AGENTS.md` remains the source of
truth.
