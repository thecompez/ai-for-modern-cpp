# Agent Knowledge Map

This directory turns the canonical rules in `docs/policy/` (routed by `AGENTS.md`) into task-specific
engineering guidance. It exists to improve agent decisions, not to duplicate
policy.

## Truth Hierarchy

```text
Higher-priority human and platform instructions
    ↓
AGENTS.md — mandatory routing
    ↓
docs/policy/ — canonical normative rules
    ↓
docs/agent/* — task-specific interpretation and decision support
    ↓
docs/agent/PATTERNS.md and executable source — examples and proof
    ↓
evals/* — behavior assessment
```

If a guide conflicts with a canonical policy file, follow the policy, report the conflict,
and update the guide in the same change when authorized.

## Routing Map

Agentic governance, context and consumer policy migration:
[Governance](AGENT_GOVERNANCE.md), [Context](CONTEXT_ENGINEERING.md),
[Policy migration](POLICY_MIGRATION.md), [Records](RECORD_VALIDATION.md),
[Specification](SPEC_DRIVEN_DEVELOPMENT.md), [Multi-agent](MULTI_AGENT_ENGINEERING.md),
[Adapters](AGENT_ADAPTERS.md), [Advanced C++](ADVANCED_ENGINEERING.md).
[Persistent orchestration](PERSISTENT_ORCHESTRATION.md) and [OpenAI Dot adapter](orchestration/OPENAI_DOT.md) apply only to authorized cross-session missions.

Namespace usage, aliases and name lookup: [NAMESPACE_USAGE.md](NAMESPACE_USAGE.md)
(SYN-013, FEAT-009 and module ownership).

Container engineering: [decision entry point](containers/README.md) (FEAT-026–033),
with family guides for sequence, inplace_vector, associative, adaptors,
views/resources and [Hive](containers/HIVE.md) (FEAT-018).
Constraint semantics, resource governance and scalable persistence: [Constraints and resources](CONSTRAINTS_AND_RESOURCES.md) (CST-001–014).
Type selection and numeric safety: [Type selection](TYPE_SELECTION.md) (FEAT-034–039).
Binary resources and #embed: [Resource embedding](RESOURCE_EMBEDDING.md)
(FEAT-019–020).

SIMD, vectorization, CPU dispatch, data layout and cache work: load
[SIMD](performance/SIMD.md) and the relevant linked guides (PERF-036–040).

| Question | Read |
|---|---|
| May I start creating this new project yet? | `START_PROJECT.md` before every other guide |
| Choose architecture, requirements, ADR and fitness | `architecture/ARCHITECTURE_SELECTION.md`, `architecture/ARCHITECTURE_DECISIONS.md` |
| Design patterns and DDD | `architecture/DESIGN_PATTERNS.md` |
| Distributed / local-first / plugins / data-oriented | `architecture/DISTRIBUTED_SYSTEMS.md` |
| Production / API / security / operations | `production/PRODUCTION_ENGINEERING.md` |
| Where should this behavior live? | `ARCHITECTURE.md` |
| Is this declaration or implementation? | `MODULES.md` and `SOURCE_LAYOUT.md` |
| What should this symbol be called? | `NAMING.md` |
| Which upstream C++ Core Guidelines apply to this C++ task? | `CORE_GUIDELINES.md` and applicable routed guides |
| How should I collect measurements and diagnose failures? | `PERFORMANCE.md` (PERF-041), `ERRORS_AND_RESOURCES.md` and `production/PRODUCTION_ENGINEERING.md` |
| How should I design for performance, profile, benchmark or prevent regressions? | `PERFORMANCE.md` (rules, diagrams and in-place code), with `PERFORMANCE_EXAMPLES.md` for extended exercises, then `TESTING_AND_VERIFICATION.md` and relevant safety guides |
| Which C++ syntax and style shape is required? | `SYNTAX_AND_STYLE.md` and `SOURCE_LAYOUT.md` (SYN-004, SYN-017, SYN-024–SYN-033, VER-020) |
| When should I use or avoid C++ attributes? | `ATTRIBUTES.md`, then `SYNTAX_AND_STYLE.md` as needed |
| Enable optional compiler-assisted safety? | `PRE_SAFETY.md`, `CMAKE_AND_TOOLCHAINS.md` (SAFE-021–SAFE-028, BLD-018–BLD-019) |
| Is this input/view/thread/coroutine code memory-safe and validated? | `SAFETY_AND_LIFETIME.md`, then `ERRORS_AND_RESOURCES.md` as needed |
| Can container capacity, invalidation, arithmetic or object lifetime introduce UB? | `SAFETY_AND_LIFETIME.md` (SAFE-014–SAFE-020), then `PATTERNS.md` |
| Which new C++20, C++23 or C++26 feature fits here? | `CPP20_26_FEATURES.md`, `MODERN_LANGUAGE.md` (FEAT-007–FEAT-010) and the relevant safety/attribute guide |
| How should declaration ownership, I/O, time, literal encoding, deleted functions, stack traces or assembly be handled? | `LANGUAGE_AND_SYSTEM_BOUNDARIES.md` (MOD-013–MOD-014, FEAT-012–FEAT-017) and applicable routed guides |
| Which obsolete, removed or behavior-changing APIs need migration? | `COMPATIBILITY_AND_MIGRATION.md` (FEAT-005, FEAT-011) and `MODERN_LANGUAGE.md` |
| Is a draft C++26 Contract appropriate while ISO standardization is unsettled? | `CPP20_26_FEATURES.md` (FEAT-006), then `SAFETY_AND_LIFETIME.md` (SAFE-010) |
| How should I organize classes, lifecycle state, aggregates, domain values, or layout contracts? | `DATA_MODELING.md` (MDL-001–MDL-008), then `API_DESIGN.md`, `LIBRARY_AND_SDK_DESIGN.md` for implementation hiding, and applicable safety/performance guides |
| What should the public contract expose? | `API_DESIGN.md` and `ATTRIBUTES.md` for attribute contracts |
| How should a public SDK/library expose modules and compatibility headers, package artifacts and verify consumers? | `LIBRARY_AND_SDK_DESIGN.md` (MOD-015–030, BLD-020–026, VER-019–021) |
| Is this `expected`, an exception, or RAII? | `ERRORS_AND_RESOURCES.md` |
| Where does OS-specific code belong? | `PLATFORM_BOUNDARIES.md` |
| How should application icons and in-application brand marks be designed, generated, packaged, and verified? | `APP_ICONS_AND_BRANDING.md`, then `PLATFORM_BOUNDARIES.md` and `QT_QUICK_UI.md` when applicable |
| What interface should an unspecified interactive application use? | `QT_QUICK_UI.md`, then `ARCHITECTURE.md` |
| How should a Qt interface be designed and implemented? | `QT_QUICK_UI.md` |
| How should modules and standard headers be configured? | `CMAKE_AND_TOOLCHAINS.md`, then `COMMON_FAILURES.md` |
| How do new projects use `import std;` and qualify each target? | `IMPORT_STD_CMAKE45.md`, then `MODULES.md` |
| What CMake baseline should a generated Qt Quick project start from? | `PROJECT_CMAKE_BASELINE.md`, then `CMAKE_AND_TOOLCHAINS.md` and `QT_QUICK_UI.md` |
| How do I create a visual roadmap or report evidence-based progress? | `ROADMAP_AND_STATUS.md` (RDM-001–RDM-005) |
| Which execution intensity, verification ceiling and stop condition apply? | `../policy/EXECUTION_PROFILES.md` (PRF-001–010), `EXECUTION_DISCIPLINE.md` |
| How do I execute or resume a multi-package mission? | `EXECUTION_DISCIPLINE.md` (EXE-001–EXE-008), canonical product roadmap and checkpoint |
| How much should I inspect, delegate, build, or retest? | `EXECUTION_DISCIPLINE.md` |
| What and how should I test? | `TESTING_AND_VERIFICATION.md` |
| What does approved code look like? | `PATTERNS.md` |

## Decision Workflow

Before editing:

1. For a new product or project, pass the project-name gate in
   `START_PROJECT.md`; if the name is missing, ask and stop before writing.
2. Identify the requested outcome.
3. Inspect the working tree and current diff.
4. Identify the owning subsystem.
5. Select the guides from the routing map.
6. Read the selected guides completely.
7. Inspect the relevant source, CMake target, and tests.
8. State any assumption that materially affects the design.

After editing:

1. Classify the change as `V0` through `V4`.
2. Reuse a compatible build tree for incremental `V1`/`V2` verification.
3. Build the smallest affected production surface and run relevant tests/lint/smoke.
4. After a failure, rerun from the earliest stage invalidated by the fix.
5. Escalate to structural or clean full verification only when the changed
   surface or final claim requires it.
6. Run the knowledge contract for policy or documentation changes.
7. Inspect the final diff and `git diff --check` when git metadata is available.
8. Record exact evidence, selected verification level, and limitations. Stop a
   bounded request; in continuous mode checkpoint and deliver if authorized,
   then select the next eligible increment under EXE-004 only while PRF permits.

## Knowledge Maintenance

A durable correction belongs in one or more of these surfaces:

| Correction type | Durable destination |
|---|---|
| Repository-wide invariant | Owning normative file in `docs/policy/`; route via `AGENTS.md` |
| Task-specific reasoning | Relevant guide in this directory |
| Reviewable condition | `docs/REVIEW.md` |
| Common good/bad shape | `PATTERNS.md` |
| Reproducible behavioral challenge | `evals/` |
| Enforceable repository invariant | `tests/knowledge_contract.cmake` |

Do not promote incidental preferences or one-off fixes into global rules.
