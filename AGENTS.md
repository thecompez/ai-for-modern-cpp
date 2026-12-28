# AI for Modern C++ — Agent Entry Point

Read this file before any task. The canonical normative rules have moved to
`docs/policy/`; this bootstrap is the authoritative routing contract.
Read [FOUNDATIONS](docs/policy/FOUNDATIONS.md) and
[VERIFICATION_AND_DELIVERY](docs/policy/VERIFICATION_AND_DELIVERY.md) for
every task, along with [AGENT_GOVERNANCE](docs/policy/AGENT_GOVERNANCE.md).
Read the complete applicable policy families below before
planning or editing; do not rely on summaries or rule names alone.

| Policy | Applicability |
|---|---|
| [EXECUTION_PROFILES](docs/policy/EXECUTION_PROFILES.md) | Every task: active intensity, limits, mission and stop conditions |
| [FOUNDATIONS](docs/policy/FOUNDATIONS.md) | Every task: initiation, scope, execution, roadmap and resource discipline |
| [ARCHITECTURE](docs/policy/ARCHITECTURE.md) | Architecture, module ownership, persistence, subsystem boundaries |
| [CPP_ENGINEERING](docs/policy/CPP_ENGINEERING.md) | Any C++ change/review; also all constraint, resource and capacity changes/reviews (CST), including SQL-only work |
| [PLATFORM_AND_BUILD](docs/policy/PLATFORM_AND_BUILD.md) | Platform, Qt, packaging, CMake and toolchain changes |
| [VERIFICATION_AND_DELIVERY](docs/policy/VERIFICATION_AND_DELIVERY.md) | Every task: verification, security, documentation, delivery and reporting |
| [SYSTEM_DESIGN](docs/policy/SYSTEM_DESIGN.md) | New systems, architecture decisions, distributed or production changes |
| [AGENT_GOVERNANCE](docs/policy/AGENT_GOVERNANCE.md) | Every task: trust, scope, authority, context and evidence |
| [PERSISTENT_ORCHESTRATION](docs/policy/PERSISTENT_ORCHESTRATION.md) | Explicitly authorized cross-session missions, recurring supervision and recovery |

MUST/MUST NOT are binding; SHOULD deviations need rationale; MAY is
conditional. Human/platform authority takes precedence. Detailed guides
interpret, not override, canonical rule files. Report conflicts.
For a new project establish its human-approved name first (INI-001–004);
for external use pin and record the exact knowledge revision and files
actually read. Do not create files before the name and implementation
scope are established. A review-only request is read-only.
For established projects, `execute` and `resume` follow the persisted
mission contract subject to PRF-003–006; `status` is read-only. Git/deployment authorization is
independent. Never fabricate verification or progress.
For a C++ task read CPP_ENGINEERING and applicable architecture/build rules
even when the change is small. Apply NAM-004/005 to all introduced or modified
identifiers, including constants at every scope; imported `k` prefixes are not
an exception. Check the final changed identifiers without unrelated rename churn.
For new C++ code, use direct explicit returns for readable results such as
`std::expected<void, Error>` (SYN-001), lowercase exact-width aliases such
as `u8` when needed (NAM-003, SYN-017), and Allman braces for classes,
structs and function definitions (SYN-029). Preserve compact simple enums.
Apply CST-001–014 at every intensity and across C++, SQL, APIs and storage:
no unsupported product ceilings or invented resource budgets; retain necessary
security and integrity controls. Read the routed constraint guide when relevant.
Use the relevant guides below. If a required
policy cannot be loaded, report the limitation and stop affected work.

## Execution Intensity

Read [EXECUTION_PROFILES](docs/policy/EXECUTION_PROFILES.md) before discovery.
Begin every response with exactly one of `Execution Level: FAST`,
`Execution Level: NORMAL`, `Execution Level: HIGH`, or `Execution Level: ULTRA`.
Default to NORMAL unless the user specifies another level; honor switches
immediately (e.g. "switch to FAST", "go ultra"). Preserve active scope.
FAST: bounded/V2 maximum. NORMAL: bounded by default/V3 maximum; explicitly
authorized mission batch at most two coherent packages. HIGH/ULTRA: V4
maximum and authorized continuous missions. PRF-001–010 govern conflicting
execution defaults, never waive required safety, verification or permissions.
If required verification exceeds the ceiling, report the conflict; do not
downgrade the gate or silently change level.

## Module and artifact topology

Apply BLD-027, BLD-028 and BLD-029 to every CMake/project architecture
change. Named C++ modules are source-level ownership boundaries, not
mandatory library targets. Aggregate cohesive modules in actual reusable
library or executable targets; justify independent artifacts by real
consumer, platform, dependency, ABI or deployment needs. Never equate
archive count with compiler speed or final binary size. Preserve import
visibility, independent package ownership and target-local requirements.
Route to CMAKE_AND_TOOLCHAINS and LIBRARY_AND_SDK_DESIGN.

## Product delivery and native tooling

Product implementation is the mission; tests, tools, checkpoints and docs
support its approved acceptance criteria. Apply EXE-009/010: select the next
dependency-ready product package, implement its missing behavior, verify the
required gate, record actual progress and advance within PRF. No invented
support backlog or repeated stalled work on resume. A support-only change is
not product progress unless it fulfills an approved deliverable or removes a
specific blocker; never count it as acceptance of the dependent product task.

EFF-011/012 apply to **all C++ consumer projects**, not just this repository.
Do not create Python scripts, inline Python helpers or Python test/generator
dependencies for C++ project work. Prefer existing C++ targets and CMake/CTest
(Qt Test/QML Test where applicable). Do not create a new tool if an existing
command suffices. Explicitly approved exceptions and existing third-party
tooling retain their scope; do not delete unrelated existing scripts.

## Repository maintenance

For this knowledge repository itself, keep executable tooling and reference
implementations in C++ and CMake/CTest. Do not introduce Python scripts,
runtime dependencies, or unrelated sample applications. Retain relevant
Qt/QML fixtures, documentation, configuration and thin platform/CI launchers.
The standalone host source audit may use C++20 to bootstrap older toolchains;
the main reference project retains its C++26 configuration.

## 3. Task Routing

After reading this file, load the applicable canonical policy files listed above, then the guides required for the task.

| Task | Required guide |
|---|---|
| Start a new product, project, repository, or idea implementation | `docs/agent/START_PROJECT.md` before every other routed guide |
| Select or change a system architecture or start a product | `docs/agent/architecture/ARCHITECTURE_SELECTION.md`, `docs/agent/architecture/ARCHITECTURE_DECISIONS.md` |
| Select patterns, DDD, SOLID or model domain boundaries | `docs/agent/architecture/DESIGN_PATTERNS.md` |
| Distributed, event-driven, local-first, plugin or data-oriented architecture | `docs/agent/architecture/DISTRIBUTED_SYSTEMS.md` |
| API, production security, reliability, observability, dependencies, packaging or deployment | `docs/agent/production/PRODUCTION_ENGINEERING.md` |
| Understand repository structure or introduce a subsystem | `docs/agent/ARCHITECTURE.md` |
| Add or change a C++ module | `docs/agent/MODULES.md`, `docs/agent/NAMING.md`, `docs/agent/SYNTAX_AND_STYLE.md`, and `docs/agent/SOURCE_LAYOUT.md` |
| Audit namespace usage, using-directives, aliases or name lookup | `docs/agent/NAMESPACE_USAGE.md`, `docs/agent/MODULES.md`, and `docs/agent/MODERN_LANGUAGE.md` |
| Write or review C++ syntax, identifiers, or formatting | `docs/agent/SOURCE_LAYOUT.md`, `docs/agent/SYNTAX_AND_STYLE.md` and `docs/agent/NAMING.md`; also `docs/agent/ATTRIBUTES.md` when attributes are involved |
| Design or review classes, member groups, synchronized state, data layout, aggregates or domain values | `docs/agent/DATA_MODELING.md`, `docs/agent/API_DESIGN.md`, and applicable safety/performance guides; `docs/agent/LIBRARY_AND_SDK_DESIGN.md` for implementation hiding at a binary boundary |
| Design, distribute or review a public library, SDK or framework (including public headers, modules, ABI or packaging) | `docs/agent/LIBRARY_AND_SDK_DESIGN.md`, `docs/agent/MODULES.md`, `docs/agent/API_DESIGN.md`, `docs/agent/CMAKE_AND_TOOLCHAINS.md`, and `docs/agent/TESTING_AND_VERIFICATION.md` |
| Design or review a public API | `docs/agent/API_DESIGN.md`, `docs/agent/ERRORS_AND_RESOURCES.md`, and `docs/agent/ATTRIBUTES.md` for attribute contracts; `docs/agent/SAFETY_AND_LIFETIME.md` when borrowing or concurrency applies |
| Add or audit C++ attributes, annotations, or attribute portability | `docs/agent/ATTRIBUTES.md` and `docs/agent/SYNTAX_AND_STYLE.md` |
| Introduce, change or review constants, quotas, limits, resource budgets, capacity, pagination or persistent cardinality | `docs/agent/CONSTRAINTS_AND_RESOURCES.md` and the actual owning persistence/safety/performance guides |
| Add ownership, handles, files, sockets, or threads | `docs/agent/ERRORS_AND_RESOURCES.md` and `docs/agent/SAFETY_AND_LIFETIME.md` |
| Async/concurrency, PMR, mdspan/linalg, compile-time reflection, ABI or FFI | `docs/agent/ADVANCED_ENGINEERING.md` and applicable safety/build guides |
| Process untrusted data, binary packets, ranges, coroutines, integer sizes or concurrent state | `docs/agent/SAFETY_AND_LIFETIME.md` |
| Select or review scalar types, numeric representation, conversions, floating-point precision, bytes, size/difference types or RTTI | `docs/agent/TYPE_SELECTION.md`, `docs/agent/SAFETY_AND_LIFETIME.md`, and applicable data-modeling/performance guides |
| Select, review or migrate any C++ container, adaptor, view or allocator-aware storage | `docs/agent/containers/README.md` and the relevant family guide (SEQUENCE, INPLACE_VECTOR, ASSOCIATIVE, ADAPTORS, VIEWS_AND_RESOURCES, HIVE); applicable safety/performance guides |
| Select or migrate std::hive, stable element storage or churn-heavy containers | `docs/agent/containers/HIVE.md` and applicable safety/performance guides |
| Embed binary resources, #embed or generated initializer fallback | `docs/agent/RESOURCE_EMBEDDING.md` and applicable build/security guides |
| Write or review containers, indexing, iterator stability, arithmetic, object lifetime or UB-prone operations | `docs/agent/SAFETY_AND_LIFETIME.md` and `docs/agent/PATTERNS.md` |
| Select a C++20/23/26 language or library feature | `docs/agent/CPP20_26_FEATURES.md`, `docs/agent/MODERN_LANGUAGE.md`, and applicable safety/attribute guides |
| Design or review declaration ownership, I/O, time, string literals, deleted operations, diagnostics or assembly | `docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md` and the applicable module, safety, attribute or platform guides |
| Audit obsolete APIs, compatibility or migrate a C++ standard | `docs/agent/COMPATIBILITY_AND_MIGRATION.md`, `docs/agent/MODERN_LANGUAGE.md`, and `docs/agent/CPP20_26_FEATURES.md` |
| Any C++ design, implementation, refactor or review | `docs/agent/CORE_GUIDELINES.md` and applicable routed guides |
| SIMD, vectorization, CPU dispatch, data layout or cache-sensitive optimization | `docs/agent/performance/SIMD.md` and applicable linked guides, `docs/agent/PERFORMANCE.md` |
| Investigate performance, optimize a hot path, or change performance-sensitive code | `docs/agent/PERFORMANCE.md`, `docs/agent/CORE_GUIDELINES.md`, and applicable safety/verification guides |
| Model enum values, flags, primitive aliases or binary tables | `docs/agent/SOURCE_LAYOUT.md`, `docs/agent/TYPE_SELECTION.md` and `docs/agent/SAFETY_AND_LIFETIME.md` (SYN-004, SYN-017, SYN-024–033). Check representation compatibility and semantic groups beyond formatter coverage |
| Instrument performance or diagnose failures | `docs/agent/PERFORMANCE.md` (PERF-027, PERF-041), `docs/agent/ERRORS_AND_RESOURCES.md` and `docs/agent/production/PRODUCTION_ENGINEERING.md` |
| Add OS-specific behavior or select hardware, graphics, network or storage backends | `docs/agent/PLATFORM_BOUNDARIES.md` |
| Create, replace, package, or verify application icons or in-application brand marks | `docs/agent/APP_ICONS_AND_BRANDING.md`, `docs/agent/PLATFORM_BOUNDARIES.md`, and `docs/agent/QT_QUICK_UI.md` when the mark appears in the interface |
| Select the interface for an unspecified user-facing interactive application | `docs/agent/QT_QUICK_UI.md` and `docs/agent/ARCHITECTURE.md` |
| Design or implement a Qt graphical interface | `docs/agent/QT_QUICK_UI.md`, `docs/agent/ARCHITECTURE.md`, and `docs/agent/NAMING.md` |
| Generate a new C++ project or Qt Quick baseline | `docs/agent/START_PROJECT.md`, `docs/agent/PROJECT_CMAKE_BASELINE.md`, and the runnable `examples/import-std-starter/`; also read `docs/agent/QT_QUICK_UI.md` for Qt |
| Change CMake, compilers, modules, or standard-library integration | `docs/agent/CMAKE_AND_TOOLCHAINS.md` and `docs/agent/IMPORT_STD_CMAKE45.md` |
| Enable or audit compiler-assisted Pre-Safety | `docs/agent/PRE_SAFETY.md`, `docs/agent/CMAKE_AND_TOOLCHAINS.md`, and `docs/agent/SAFETY_AND_LIFETIME.md` |
| Add or change behavior | `docs/agent/TESTING_AND_VERIFICATION.md` |
| Select or switch execution intensity, bound discovery or decide when to stop | `docs/policy/EXECUTION_PROFILES.md`, `docs/agent/EXECUTION_DISCIPLINE.md` |
| Start or resume a project/roadmap mission (`execute`, `resume`) | `docs/agent/EXECUTION_DISCIPLINE.md`, `docs/agent/ROADMAP_AND_STATUS.md`, and the project's existing roadmap/checkpoint when applicable under PRF |
| Create, update, audit or display a roadmap, phase status or project progress (`status`) | `docs/agent/ROADMAP_AND_STATUS.md` and canonical project evidence |
| Control exploration, tool usage, subagents, verification cost or stalled product execution | `docs/agent/EXECUTION_DISCIPLINE.md` |
| Create or change project tests, generators, scripts or native tooling | `docs/agent/TESTING_AND_VERIFICATION.md`, `docs/agent/CMAKE_AND_TOOLCHAINS.md` as applicable; EFF-011/012 |
| Diagnose a known build or module failure | `docs/agent/COMMON_FAILURES.md` |
| Learn approved and forbidden code shapes | `docs/agent/PATTERNS.md` |
| Review a change | `docs/REVIEW.md` and all guides touched by the diff |
| Evaluate agent behavior | `evals/README.md`, `evals/CONTROLLED_EVALUATION.md` and the relevant scenario suite |
| Select, audit or migrate policy | `docs/agent/POLICY_MIGRATION.md`, `docs/agent/CONTEXT_ENGINEERING.md` |
| Resolve agent authority, approvals, tool access or exceptions | `docs/agent/AGENT_GOVERNANCE.md` |
| Specify requirements and acceptance traceability | `docs/agent/SPEC_DRIVEN_DEVELOPMENT.md`, `docs/agent/RECORD_VALIDATION.md` |
| Delegate independent work or recover shared state | `docs/agent/MULTI_AGENT_ENGINEERING.md` |
| Establish or operate persistent cross-session supervision (Dot or another supported host) | `docs/agent/PERSISTENT_ORCHESTRATION.md`, `docs/agent/MULTI_AGENT_ENGINEERING.md`, and the applicable host adapter |
| Adapt to a coding-agent client | `docs/agent/AGENT_ADAPTERS.md` |

Do not load every detailed guide by default. Route by task, then read each
selected guide completely.

---
