# AI for Modern C++

An executable knowledge base that teaches AI coding agents how to understand,
design, modify, verify, and review modern C++ repositories.

<p align="center"><img src="./ai-config-cpp.jpg" alt="AI for Modern C++" width="100%"></p>

This repository combines five forms of knowledge:

1. **Rules** — stable, enforceable policy in `docs/policy/`, routed by `AGENTS.md`.
2. **Routing** — task-specific guides under `docs/agent/`.
3. **Patterns** — explicitly labeled correct and incorrect examples.
4. **Executable proof** — module-based C++26 source code that must build.
5. **Evals** — scenarios that test whether an AI agent applies the rules.

Every C++ change also follows the [Core Guidelines applicability map](docs/agent/CORE_GUIDELINES.md)
and the [performance engineering policy](docs/agent/PERFORMANCE.md) (PERF-001–PERF-040, including hardware-aware extreme performance engineering and [C++26 SIMD](docs/agent/performance/SIMD.md)):
efficient defaults, measured optimization, safety-preserving decisions and
regression evidence. The guide includes [visual models of data layout, SIMD, memory, and hardware ceilings](docs/agent/PERFORMANCE.md#extreme-performance-engineering-perf-009perf-035). See the [performance and guidelines evals](evals/core_guidelines_and_performance.md).

The safety contract explicitly covers undefined-behavior prevention, including
reserved capacity versus constructed elements, iterator invalidation,
initialization and object lifetime, arithmetic and API preconditions, and
unsynchronized shared state. See [SAFE-014–SAFE-020](docs/policy/CPP_ENGINEERING.md#11a-modern-c20-safety-and-lifetime-rules),
[the safety guide](docs/agent/SAFETY_AND_LIFETIME.md), and
[adversarial safety evals](evals/modern_cpp_safety.md).

It is intentionally strict. The goal is not to collect isolated language
features or become an application product. The goal is to make high-quality
modern C++ engineering behavior legible and repeatable for AI agents.

> [!IMPORTANT]
> **C++26 standardization and Contracts — status as of 10 December 2026.**
> The C++26 Draft International Standard ballot was [reported as
> disapproved](https://train-it.eu/blog/cpp26-contracts-the-ballot-result/).
> At the November 16–21 Búzios meeting, WG21 retained Contracts and
> [approved a revised DIS for a new ballot](https://cppalliance.org/newsmedia/news/b%C3%BAzios-trip-report-what-the-c26-ballot-taught-us/),
> including an always-enforced assertion option. Final publication is not
> established. This **does not invalidate** existing
> working C++26 builds or project modules. Keep the C++26 reference
> target, and verify each draft-only facility against the actual compiler,
> standard library and Qt kit instead of rolling back automatically.
>
> **Do not automatically adopt draft C++26 Contracts** (`pre`, `post`,
> `contract_assert`) in production code or public APIs. Checking may be
> ignored depending on evaluation semantics; Contracts do not replace
> unconditional input validation, authorization or recoverable errors.
> Explicitly approved experiments need isolated opt-in use, documented
> compiler/version/flags, a non-Contracts fallback, and tests with checks
> enabled and disabled. See [FEAT-006](docs/agent/CPP20_26_FEATURES.md#feat-006--provisional-contracts-adoption-gate),
> [SAFE-010](docs/agent/SAFETY_AND_LIFETIME.md#safe-010-c26-contracts-are-not-input-validation)
> and [WG21 P4433R0](https://wg21.link/P4433R0).

## Knowledge Architecture

```mermaid
flowchart TB
    Human["Human intent and corrections"] --> Contract["AGENTS.md + docs/policy/<br/>Canonical knowledge contract"]

    Contract --> Routing["Task routing"]
    Routing --> Guides["docs/agent<br/>Decision guides"]
    Guides --> Patterns["Correct / incorrect patterns"]

    Contract --> Workflows[".agents/skills and .claude/commands"]
    Workflows --> Agent["AI plans, edits, reviews, and reports"]

    Contract --> Proof["Executable C++26 reference"]
    Proof --> Build["CMake + Ninja + C++ modules"]
    Build --> Tests["Behavior tests + knowledge contract"]

    Contract --> Evals["Agent behavior scenarios"]
    Evals --> Agent

    Tests --> Evidence["Observed verification evidence"]
    Agent --> Evidence
    Evidence --> Human
```

## How An Agent Uses The Repository

```text
Read AGENTS.md and applicable canonical policy families
    ↓
Classify the task and verification level
    ↓
Read only the routed task guides
    ↓
Inspect the owning code, tests, and current diff
    ↓
Apply the smallest rule-compliant change
    ↓
Run affected-surface verification; rerun only invalidated stages
    ↓
Escalate to clean/full verification only when the change or final claim requires it
    ↓
Report exact evidence and NOT VERIFIED layers
    ↓
Bounded task: stop; authorized mission: checkpoint and chain only within PRF limits
```

## Repository Map

```text
AGENTS.md                  Compact mandatory policy routing entry
docs/policy/               Canonical policy families and stable rule identifiers
CLAUDE.md                  Claude Code entry point
.agents/skills/            Codex-compatible repository workflows
.claude/commands/          Claude Code workflow adapters
docs/agent/                Task-specific engineering decision guides, including execution discipline
docs/REVIEW.md             Rule-driven review checklist
docs/MCP.md                Safe tool and context policy
evals/                     Agent behavior scenarios and scoring rubric
cmake/                     Copy-ready generated-project preflight checks
src/                       Executable module-based proof of the rules
tests/                     Behavior tests and knowledge-contract checks
.github/workflows/ci.yml   macOS and Linux verification
CMakeLists.txt             Project-module and standard-header integration
```

Start with [`AGENTS.md`](AGENTS.md), then load the applicable canonical policy files and routed guides.
The detailed knowledge map is in
[`docs/agent/README.md`](docs/agent/README.md).

## Continuous Project Execution

For an established project using this knowledge contract, send one word:

- `execute` — activate the approved roadmap mission without resetting progress.
- `resume` — recover the persistent checkpoint and continue from actual evidence.

The active [execution intensity](docs/policy/EXECUTION_PROFILES.md) controls
continuation: FAST is bounded; NORMAL (default) selects one coherent package
for execute/resume and at most two for an explicit mission. HIGH/ULTRA chain
eligible packages within the approved mission without routine confirmation. Narrow
fixes and review-only requests retain their original scope. The project owns
its roadmap, acceptance criteria, execution checkpoint and explicit Git policy;
this knowledge base supplies the reusable engineering lifecycle (`EXE-001`
through `EXE-008`). See [Execution And Resource Discipline](docs/agent/EXECUTION_DISCIPLINE.md).
The commands do not grant production/deployment or Git permissions and do not
extend session limits or start background execution. New sessions can recover
via `resume` when project context and files are available.

## Execution Intensity

Declare `Execution Level: NORMAL` (or FAST, HIGH, ULTRA) at the start of
all responses. Use `switch to FAST`, `switch to HIGH`, or `go ultra` to
change levels immediately. The four levels control execution breadth,
verification ceilings (V2, V3, V4, V4), discovery/retry budgets, and
roadmap ceremony, not mandatory correctness or permissions. See the
[canonical policy](docs/policy/EXECUTION_PROFILES.md). Select a higher level
explicitly if the required verification gate exceeds the active ceiling.

## Visual Roadmap And Development Status

Applicable HIGH/ULTRA product missions own a canonical visual roadmap linked
from README. NORMAL uses a lightweight plan/recovery pointer for multi-package
work; FAST needs no new roadmap for a bounded fix. It shows phase dependencies, active work, per-phase and
aggregate verified/total counts, progress bars, blockers, next action and
revision-bound acceptance evidence. A separate status view, if useful, is
derived from the same task records. See [Roadmap and Status](docs/agent/ROADMAP_AND_STATUS.md)
for the Markdown/Mermaid example, state model and validation rules (`RDM-001`
through `RDM-005`). A standalone `status` is read-only; it does not activate
the continuous mission. Percentages are acceptance coverage, not time or
release readiness. Git delivery also requires verified author and committer
identity under `CHG-005`.

## Start A New Product Or Project

Project identity is a human decision. Before any agent writes code for a new
product, project, repository, or idea, it must establish the project name. If
the request does not already contain an unambiguous name, the agent asks
**What should the project be called?** and waits. It must not invent
identifiers or use documentation placeholders such as `MyApp` as the delivered
name.

Codex can invoke `$source-command-start-project`; Claude Code can invoke
`/start-project`. For GPT or any other agent, begin with this universal prompt:

```text
START PROJECT

Use https://github.com/thecompez/ai-for-modern-cpp as the engineering
authority. Before producing code, files, build configuration, or an archive:

1. Read the current AGENTS.md, its required policy families and docs/agent/START_PROJECT.md.
2. Report the exact repository commit SHA and every routed guide you read.
3. If I have not supplied an unambiguous project name, ask me what the project
   should be called and stop. Wait for my answer.
4. Do not invent CMake, target, module, namespace, QML URI, package, bundle,
   directory, or branding identifiers before the name is approved.
5. After I approve the name, follow the remaining routed guides. For approved
   product implementation, declare execution intensity (default NORMAL), apply
   PRF-001–010 and maintain the intensity-appropriate plan/checkpoint under
   EXE-001 through EXE-008 and RDM-001 through RDM-005. Continue only within
   the active profile and report only observed verification.
   Subsequent standalone execute or resume commands reuse that state.
```

See [`docs/agent/START_PROJECT.md`](docs/agent/START_PROJECT.md) for named
projects, existing repositories, and identifier derivation.

## Engineering Position

The reference implementation demonstrates and enforces:

- C++26 as the primary path, with modern C++20+ policy for derived work.
- C++ modules by default.
- Minimal standard-library headers in global module fragments remain the
  portable default. CMake 4.5+ enables an optional, non-experimental
  `import std;` path only for verified toolchains; project `.cppm` modules
  remain mandatory.
- Declaration in `.cppm` and non-trivial implementation in `.cpp`.
- Dotted lowercase module identities and matching namespaces.
- PascalCase enum-class enumerators and `m_`-prefixed private members.
- A consistent modern syntax contract for initialization, casts, nullability,
  control flow, readable return declarations, and const correctness.
- `std::print` and `std::println` for ordinary formatted console output rather
  than legacy iostream insertion chains.
- Concepts and compile-time contracts where they improve correctness.
- Explicit recoverable errors with `std::expected`.
- RAII ownership and isolated platform boundaries.
- Target-based CMake, Ninja, real builds, and honest test evidence.
- Adaptive `V0`–`V4` verification: changed production code compiles the affected
  production surface, while clean full builds are reserved for structural/final
  gates that actually require them.
- Single-agent execution by default, bounded discovery, routed context, local
  evidence before web research, incremental build-tree reuse, causal reruns, and
  explicit stop conditions.
- Qt Quick/QML as the primary interface for new user-facing interactive
  applications when the surface is unspecified, with C++ module-based domain
  behavior and an explicit presentation boundary.
- Product-specific UI/UX decisions instead of generic repetitive screen
  recipes, with QML and presentation assets grouped under a top-level `ui/`
  boundary.
- Platform-native application icon and branding workflows that separate
  approved masters, Apple/non-Apple compositions, generated packaging artifacts,
  and crisp in-application marks instead of copying one bitmap everywhere.
- Explicit layout contracts for content bounds, grids, alignment lines,
  spacing, repeated-control metrics, safe insets, and compact/standard/wide
  composition instead of relying on layout containers alone.
- Rendered visual acceptance across representative sizes, appearance modes, and
  content states, with clipping, alignment, balance, typography, contrast, and
  accidental dead space reviewed before a UI is called polished.
- Explicit Qt Quick Controls style selection for custom controls, exact-type
  QML API validation, acyclic geometry, portable fonts, content-safe actions
  and popups, strict lint, and warning-fatal runtime interaction checks.
- Optional CLI adapters for automation, tests, or headless use share the same
  application and domain modules rather than duplicating behavior.
- Full-product verification: every requested surface must be enabled, built,
  tested, and smoke-checked before an archive is called ready. A passing core
  build never substitutes for an unbuilt Qt executable.
- No fake success reports and no unrelated broad rewrites.

## Interaction Surface Default

An unspecified user-facing interactive application is not a request for a
CLI-only program. Its primary interface uses Qt 6, Qt Quick, QML, and Qt Quick
Controls. A request explicitly scoped to a CLI tool, service, library, daemon,
or headless process remains non-graphical.

A CLI may be added as a secondary adapter when it provides real automation,
testing, or headless value. The Qt Quick interface and CLI must call the same
C++ application and domain modules; neither adapter owns duplicated business
logic.

## Qt Quick UI Workflow

For a new Qt interface, invoke the repository workflow with a concrete product
goal:

```text
$source-command-design-qt-quick-ui

Create a MyApp interface with keyboard input, accessible focus, responsive
layout, explicit loading and error states, and domain logic in C++ modules.
```

The workflow requires a user-flow and visual-system pass before implementation,
including audience, information hierarchy, affordances, feedback, recovery,
content density, and a product-specific visual direction. It uses Qt Quick/QML
rather than Qt Widgets for new UI, keeps QML and visual assets under `ui/`, and
verifies the C++/QML boundary. See
[`docs/agent/QT_QUICK_UI.md`](docs/agent/QT_QUICK_UI.md).

When QML uses responsibility-based subdirectories, generated projects select
QTP0004 through a minimum-version-compatible guard before QML module
registration. A missing `.qmltypes` file after an earlier failed CMake Generate
step is treated as a cascading symptom. Nested `QML_ELEMENT` adapter headers are
also added to the owning target's include path so generated registration code
can compile them by basename.

Generated QML sources remain project-relative and receive deterministic
resource aliases: the architectural `ui/` prefix is removed from the runtime
module namespace while `pages/`, `components/`, and `theme/` remain intact.
The root alias stays `Main.qml`, so `loadFromModule` resolves it from the module
root. QML metadata is generated under a dedicated `qml/` tree and executables
under a target-local `bin/` tree, allowing the executable target and QML URI to
share the human-approved application name without a directory/file collision.
The repository includes a same-name `MyApp` Qt integration fixture that fully
links, runs strict module lint, loads the root component, and verifies the
produced paths when Qt 6.6 or newer is available.

A QObject created from QML through `QML_ELEMENT` is not declared `final`,
because Qt generates a registration wrapper derived from it. Final delivery
uses a clean Qt-enabled build, compiles all generated QML/MOC/resource sources,
links the graphical executable, runs all tests, and exercises a deterministic
QML or GUI interaction flow. Custom Controls use an explicitly selected
customizable style instead of an accidental native default. Strict `qmllint`
allows zero project warnings, and runtime verification fails on component-load
errors, unsupported customization, binding loops, invalid properties, missing
fonts, clipped content, or truncated primary actions. The smoke path reaches an
explicit ready state and opens primary-path lazy controls; a fixed timer alone
is insufficient. If Qt is unavailable, the GUI is reported as `NOT VERIFIED`;
the archive is not described as final.

The complete C++ syntax and identifier contract is documented in
[`docs/agent/SYNTAX_AND_STYLE.md`](docs/agent/SYNTAX_AND_STYLE.md).
Structured source layout, declaration spacing, module section layout and
Doxygen formatting are required by
[`docs/agent/SOURCE_LAYOUT.md`](docs/agent/SOURCE_LAYOUT.md) (SYN-024–SYN-030).
Build `tools/source_audit` and run `cmake -DAUDIT=build/source-audit/aimcpp_source_audit -P scripts/check-format.cmake` for the formatting gate.
Modern aggregate and domain modeling, meaningful defaults, designated
initialization, semantic composition, lifetime and compile-time architectural
enforcement are covered in
[`docs/agent/DATA_MODELING.md`](docs/agent/DATA_MODELING.md) (MDL-001–MDL-008).
Standard C++ attributes have a dedicated **use only where appropriate**
policy, compatibility matrix and safety/ABI decision guide in
[`docs/agent/ATTRIBUTES.md`](docs/agent/ATTRIBUTES.md).
Safety-critical C++20–C++26 features have an evidence-based guide covering
bounds, ownership, parsing, integer overflow, concurrency, contracts and
foreign APIs in [`SAFETY_AND_LIFETIME.md`](docs/agent/SAFETY_AND_LIFETIME.md).
The broader, **use only when justified** feature matrix is in
[`CPP20_26_FEATURES.md`](docs/agent/CPP20_26_FEATURES.md).
The language decision matrix and edition-specific legacy migration catalogue
are in [`MODERN_LANGUAGE.md`](docs/agent/MODERN_LANGUAGE.md) and
[`COMPATIBILITY_AND_MIGRATION.md`](docs/agent/COMPATIBILITY_AND_MIGRATION.md).
The [language and system boundaries guide](docs/agent/LANGUAGE_AND_SYSTEM_BOUNDARIES.md)
adds module ownership, deleted functions, I/O, chrono, literal encoding,
stacktrace diagnostics and assembly (MOD-013–014, FEAT-012–017).
These guides distinguish standard requirements, draft features, and engineering
preferences (FEAT-005, FEAT-007–FEAT-011).
The copy-ready CMake shape for generated Qt Quick projects is documented in
[`docs/agent/PROJECT_CMAKE_BASELINE.md`](docs/agent/PROJECT_CMAKE_BASELINE.md).

## Optional Compiler-Assisted Pre-Safety

The opt-in [Pre-Safety policy](docs/agent/PRE_SAFETY.md) adds compiler-specific
safety diagnostics, STL hardening and optional analysis/instrumentation without
changing the ISO language level. Copy `cmake/AimcppPreSafety.cmake` into a
consumer project and apply `aimcpp_enable_pre_safety(target)` to each owned
target. Configure with `-DENABLE_PRE_SAFETY=ON` and optionally
`-DAIMCPP_PRE_SAFETY_PROFILE=STRICT`. Default is OFF; this is not an ISO
memory-safety guarantee.

## Build The Executable Proof

The reference build retains one deterministic architecture: project-owned
modules plus minimal standard headers, with no UUID gates or delivery switches.
CMake 4.5+ additionally supports opt-in `import std;` in separately approved,
tested projects; see
[`IMPORT_STD_CMAKE45.md`](docs/agent/IMPORT_STD_CMAKE45.md).

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure --no-tests=error
```

Expected configure evidence includes:

```text
AIMCPP_PROJECT_MODULES=ON
AIMCPP_STANDARD_LIBRARY=HEADERS
```

The build compiles `.cppm` interfaces through `FILE_SET CXX_MODULES`, consumers
import project modules, and standard headers remain in global module fragments.
No project-owned `.h` or `.hpp` fallback is created.

## Executable Reference Layout

```text
src/modern_cpp_agent/modern_cpp_agent.cppm   Exported declarations
src/modern_cpp_agent/modern_cpp_agent.cpp    Non-trivial implementation
src/main.cpp                                 Composition and usage example
tests/core_tests.cpp                         Public behavior verification
tests/knowledge_contract.cmake               Knowledge architecture regression test
```

The reference demonstrates `std::expected`, `std::optional`, `std::span`,
concepts, ranges, `constexpr`, `consteval`, `std::chrono`, `std::format`, and
`std::println` without turning the module interface into an implementation
dumping ground.

## Rule-Driven Review

Reviews cite stable identifiers rather than vague preferences:

```text
MOD-002: Exported declarations belong in .cppm.
ERR-001: Recoverable failures should use std::expected.
VER-003: Report exact commands and results.
```

Use [`docs/REVIEW.md`](docs/REVIEW.md) for the review contract and
[`evals/README.md`](evals/README.md) to evaluate agent behavior.

## Safe Tooling

The repository includes `.mcp.example.json` as a read-first starting point.
Local active configuration belongs in `.mcp.json` and must not contain committed
secrets. See [`docs/MCP.md`](docs/MCP.md).

## Portability Notes

- Project-owned modules use minimal standard headers in global module
  fragments on every toolchain.
- The default header-based build requires no standard-library module metadata
  or experimental CMake gate. CMake 4.5 import-std builds still need a supported
  installed compiler, standard library, and Ninja generator.
- Avoid `std::views::enumerate` in portable examples until the active standard
  library is verified to provide it.

## Linux GCC Build

GCC 15.x, packaged CMake 3.30/3.31, and Ninja can build the project modules
without standard-library module metadata. On Ubuntu 25.10:

```bash
sudo apt update
sudo apt install --yes cmake g++ ninja-build
bash scripts/verify-linux.sh
```

On Fedora 43:

```bash
sudo dnf install --assumeyes cmake gcc-c++ ninja-build
bash scripts/verify-linux.sh
```

## License

MIT

## Container and resource engineering

Start with [Container Engineering](docs/agent/containers/README.md) (FEAT-026–033).
All standard sequence, ordered/hash/flat associative, adaptor and array-view
families have engineering decision guidance, including
[std::inplace_vector](docs/agent/containers/INPLACE_VECTOR.md), storage and
lifetime tradeoffs, resource policies and verification. Select by proven
semantics and workload, not novelty; never mechanically replace vector.

See [std::hive](docs/agent/containers/HIVE.md) and
[#embed](docs/agent/RESOURCE_EMBEDDING.md) for FEAT-018–020, exact feature
probes, portable fallback fixtures and resource dependency tracking.
Native support is distinct from passing fallback tests.

## System architecture and production engineering

The executable [system reference slices](tests/fixtures/system_reference/README.md)
cover durable distributed replay, offline replication and versioned shared-library
plugins. Test builds require CMake, a supported C++ toolchain and SQLite 3.24+ development libraries; no Python runtime is needed. The host-only source audit utility uses portable C++20 so it can run before the C++26 project is configured.
The [actual build-graph gate](docs/agent/architecture/ARCHITECTURE_DECISIONS.md)
checks CMake codemodel and compiler scan evidence in a single-config Ninja build.
The [controlled agent evaluation protocol](evals/CONTROLLED_EVALUATION.md)
provides paired prompts, response integrity and blind review; actual model results
require authorized independent model runs.

Use [architecture selection](docs/agent/architecture/ARCHITECTURE_SELECTION.md),
[ADR and fitness](docs/agent/architecture/ARCHITECTURE_DECISIONS.md),
[design patterns and DDD](docs/agent/architecture/DESIGN_PATTERNS.md),
[distributed and local-first systems](docs/agent/architecture/DISTRIBUTED_SYSTEMS.md), and
[production engineering](docs/agent/production/PRODUCTION_ENGINEERING.md).
New projects record requirements and architecture decisions before implementation.
Use `$source-command-design-architecture` (Codex) or `/design-architecture`
(Claude Code), or follow the same routed workflow from another agent.
For consumer upgrades, pin this revision, update local routing to load all
applicable policy families, copy applicable format/fitness gates, and verify
against the consumer's own toolchains and contracts. Do not copy the entire
policy into the product AGENTS.md or assume this upstream CI proves the product.

## Agentic Engineering Framework

The [framework roadmap](docs/FRAMEWORK_ROADMAP.md) distinguishes implemented
mechanisms from independent qualification. The canonical
[agent governance](docs/policy/AGENT_GOVERNANCE.md) rules cover authority,
trust, context, coordination, evidence and migration.

Build the native C++26 module-based CLI:

```sh
cmake -S . -B build/framework -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/framework --target aimcpp
./build/framework/aimcpp doctor
./build/framework/aimcpp policy explain SYN-013
./build/framework/aimcpp policy select SYN-024:SYN-030
./build/framework/aimcpp context @ModernCpp
./build/framework/aimcpp policy diff /path/to/approved-old-checkout
```

Use --root PATH before the command for a reviewed local authority checkout.
The registry derives canonical rule blocks and routes; profiles are additive.
It does not automatically prove source compliance, grant authority or modify
consumer projects. See [policy migration](docs/agent/POLICY_MIGRATION.md),
[record validation](docs/agent/RECORD_VALIDATION.md) and
[controlled evaluation](evals/CONTROLLED_EVALUATION.md). The CMake evaluation
harness collects independently obtained model responses; it never launches
a model or executes its output. Real paired trials and client-specific
behavior remain NOT VERIFIED until independently exercised.
