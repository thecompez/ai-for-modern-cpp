# AI for Modern C++

A repository-native engineering framework for AI coding agents working on
modern C++ software — from a new product to an established codebase.
It combines canonical engineering policies, task-routed knowledge, bounded
execution, executable C++26 references and evidence-based verification.
Use it with an agent that can read repository files; it is not a model,
runtime scheduler, compiler, or automatic guarantee of correct software.

<p align="center"><img src="./ai-config-cpp.jpg" alt="AI for Modern C++" width="100%"></p>

**Start here:** [Quick start](#quick-start) · [Existing projects](#adopt-an-existing-project) ·
[New projects](#start-a-new-product-or-project) · [Execution intensity](#execution-intensity) ·
[Daily commands](#daily-workflows) · [Engineering guides](#engineering-knowledge) ·
[Optional CLI](#agentic-engineering-framework)

## Quick Start

You do not need to build the reference project or install the native CLI to
use the Markdown engineering contract. Give your coding agent access to your
product repository and a trusted checkout of this knowledge repository.
The agent must resolve the exact approved upstream revision, read AGENTS.md
and the complete mandatory and applicable policies and guides, and report
the revision and files actually read. A URL alone is not proof of adoption.

Choose the starting point and the execution intensity independently. The levels
are not sequential stages, and a project may switch levels as its needs change.

| Your situation | Start with | Suggested execution level |
|---|---|---|
| New product, architecture not established | [START PROJECT — four prompts](#start-a-new-product-or-project) | FAST / NORMAL / HIGH / ULTRA, according to scope |
| Existing project, open roadmap packages | [Adopt and continue — four prompts](#adopt-an-existing-project) | FAST / NORMAL / HIGH / ULTRA; HIGH for continuous work |
| Released product or maintenance branch | [Adopt for maintenance](#adopt-for-maintenance) | NORMAL |
| Small bug or local change | [Scoped implementation](#daily-workflows) | FAST |
| Full release qualification or deep audit | [Verification and review](#daily-workflows) | HIGH or ULTRA |

The prompts below are portable conversation instructions, not shell commands.
Use them in your coding-agent session with the intended product open. Replace
any illustrative requirements with your actual product name and requirements.
For clients that cannot read the authority, provide a trusted local checkout;
do not ask the agent to infer unread policy.

### Adopt an existing project

Choose one of the four complete prompts below when adopting a new authority
revision in an established project. The selected intensity changes the
execution budget and continuation, not the migration's correctness.
For unfinished roadmaps, HIGH is a useful default choice, not a requirement.

<details>
<summary><strong>FAST</strong> — Bounded migration or local fix</summary>

```text
Execution Level: FAST

Adopt the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin its exact repository commit SHA. Read AGENTS.md, the mandatory
and applicable policies and guides, including EXECUTION_PROFILES.md and
POLICY_MIGRATION.md. Report the authority revision and routed files read.

Inspect the existing authority revision, policy lock, agent instructions,
roadmap, checkpoint, working tree and accepted evidence as applicable.
Compare the old and new authority where available. Apply the smallest
authorized migration and verify it before updating the lock and routing.

Preserve architecture, approved scope, stable task IDs, completed work,
human edits and valid evidence. Do not restart development, reopen accepted
work without evidence of invalidation, or create duplicate trackers.
Git and deployment permissions remain unchanged.

Complete the bounded authority migration only. Do not activate a continuous
mission or create roadmap ceremony. Use the required V0–V2 gate and stop.
If the migration requires V3/V4, explain the conflict before incompatible
edits and request an explicit level switch. Report actual evidence and limits.
```

</details>

<details>
<summary><strong>NORMAL</strong> — Practical migration and one approved package</summary>

```text
Execution Level: NORMAL

Adopt the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin its exact repository commit SHA. Read AGENTS.md, the mandatory
and applicable policies and guides, including EXECUTION_PROFILES.md and
POLICY_MIGRATION.md. Report the authority revision and routed files read.

Inspect the existing authority revision, policy lock, agent instructions,
roadmap, checkpoint, working tree and accepted evidence as applicable.
Compare the old and new authority where available. Apply the smallest
authorized migration and verify it before updating the lock and routing.

Preserve architecture, approved scope, stable task IDs, completed work,
human edits and valid evidence. Do not restart development, reopen accepted
work without evidence of invalidation, or create duplicate trackers.
Git and deployment permissions remain unchanged.

Reconcile the existing state, migrate and verify the authority. Stop after
migration unless the user explicitly authorizes a bounded continuation batch;
in that case complete at most one additional coherent product package.
Use V0–V3 as required, update relevant records at handoff and stop. Do not activate an implicit
continuous mission. If a gate exceeds V3, report the conflict and request
an explicit level switch. Report observed results and the next action.
```

</details>

<details>
<summary><strong>HIGH</strong> — Migration and continued roadmap execution</summary>

```text
Execution Level: HIGH

Adopt the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin its exact repository commit SHA. Read AGENTS.md, the mandatory
and applicable policies and guides, including EXECUTION_PROFILES.md and
POLICY_MIGRATION.md. Report the authority revision and routed files read.

Inspect the existing authority revision, policy lock, agent instructions,
roadmap, checkpoint, working tree and accepted evidence as applicable.
Compare the old and new authority where available. Apply the smallest
authorized migration and verify it before updating the lock and routing.

Preserve architecture, approved scope, stable task IDs, completed work,
human edits and valid evidence. Do not restart development, reopen accepted
work without evidence of invalidation, or create duplicate trackers.
Git and deployment permissions remain unchanged.

Resume the approved remaining mission from the reconciled checkpoint.
Use coherent acceptance packages, proportional V0–V4 verification and
PRF stop conditions. Continue eligible work without routine confirmation
until the authorized mission is complete or a genuine termination condition
is reached. Record actual evidence, blockers and next action.
```

</details>

<details>
<summary><strong>ULTRA</strong> — Migration with maximum applicable assurance</summary>

```text
Execution Level: ULTRA

Adopt the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin its exact repository commit SHA. Read AGENTS.md, the mandatory
and applicable policies and guides, including EXECUTION_PROFILES.md and
POLICY_MIGRATION.md. Report the authority revision and routed files read.

Inspect the existing authority revision, policy lock, agent instructions,
roadmap, checkpoint, working tree and accepted evidence as applicable.
Compare the old and new authority where available. Apply the smallest
authorized migration and verify it before updating the lock and routing.

Preserve architecture, approved scope, stable task IDs, completed work,
human edits and valid evidence. Do not restart development, reopen accepted
work without evidence of invalidation, or create duplicate trackers.
Git and deployment permissions remain unchanged.

Resume the approved remaining mission with requirement-to-acceptance
traceability, revision-bound evidence, dependency and risk gates, and
independent review where required. Use proportional V0–V4 verification;
do not run a full release gate unless the scope requires it. Continue
authorized eligible work under PRF/EXE stop conditions. Record exceptions,
unverified layers, blockers and the next action.
```

</details>

For a legacy project without a policy lock, establish the initial reviewed
authority and record its applicability; do not invent a prior revision.
For projects already pinned to the intended revision, reuse it rather than
migrating again. See [policy migration](docs/agent/POLICY_MIGRATION.md)
and [record validation](docs/agent/RECORD_VALIDATION.md). When a larger
consumer migration is not authorized, report the necessary changes instead
of applying them. No prompt grants unrelated product, Git or deployment
permissions.

### Adopt for maintenance

The following bounded maintenance prompt uses NORMAL. Choose FAST for a
small compatible migration, or HIGH/ULTRA when deeper applicable verification
is needed. In each case retain the explicit stop after migration.

```text
Execution Level: NORMAL

Adopt the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin the exact revision; read AGENTS.md and the mandatory
and applicable policy families and guides. Review the existing authority,
local instructions and policy lock. Apply and verify only the necessary
governance migration, preserving product behavior, public contracts,
architecture and valid evidence.

Apply the updated authority to future requested changes.
Do not activate a continuous mission, reopen completed phases,
or perform unrelated refactoring. Stop after the migration.
```

After adoption, ordinary requests do not need to repeat the full authority
prompt. Reuse the pinned revision until an approved upgrade.

## What The Framework Provides

This repository combines five forms of knowledge:

1. **Rules** — stable, enforceable policy in `docs/policy/`, routed by `AGENTS.md`.
2. **Routing** — task-specific guides under `docs/agent/`.
3. **Patterns** — explicitly labeled correct and incorrect examples.
4. **Executable proof** — module-based C++26 source code that must build.
5. **Evals** — scenarios that test whether an AI agent applies the rules.

Every C++ change also follows the [Core Guidelines applicability map](docs/agent/CORE_GUIDELINES.md)
and the [performance engineering policy](docs/agent/PERFORMANCE.md) (PERF-001–PERF-041, including hardware-aware extreme performance engineering and [C++26 SIMD](docs/agent/performance/SIMD.md)):
efficient defaults, measured optimization, safety-preserving decisions and
regression evidence. The guide includes [visual models of data layout, SIMD, memory, and hardware ceilings](docs/agent/PERFORMANCE.md#extreme-performance-engineering-perf-009perf-035). See the [performance and guidelines evals](evals/core_guidelines_and_performance.md).

The safety contract explicitly covers undefined-behavior prevention, including
reserved capacity versus constructed elements, iterator invalidation,
initialization and object lifetime, arithmetic and API preconditions, and
unsynchronized shared state. See [SAFE-014–SAFE-020](docs/policy/CPP_ENGINEERING.md#11a-modern-c20-safety-and-lifetime-rules),
[the safety guide](docs/agent/SAFETY_AND_LIFETIME.md), and
[adversarial safety evals](evals/modern_cpp_safety.md).

The framework is strict about correctness, safety and evidence, but adaptive
about execution cost. It teaches engineering decisions rather than automatic
adoption of every new language feature or unnecessary architectural ceremony.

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
Declare Execution Level; classify scope and required verification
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

## Persistent Engineering Orchestration

For explicitly authorized cross-session missions, use the
[ORC policy](docs/policy/PERSISTENT_ORCHESTRATION.md) and
[orchestration guide](docs/agent/PERSISTENT_ORCHESTRATION.md).
The host supervises and reactivates the existing EXE/PRF loop; the product
repository remains the source of truth. This is opt-in, not an always-running
repository service. It does not change NORMAL defaults or grant Git permissions.

Using OpenAI Dot? Follow the [Dot setup and starter prompts](docs/agent/orchestration/OPENAI_DOT.md)
for Codex delegation, durable checkpoints, recurring supervision, and an
observed cross-session acceptance trial. If scheduling or task inspection is
unavailable, use explicit resume and report the limitation.


## Execution Intensity

Declare exactly one active level at the beginning of every agent-authored
response (including progress and final responses), for example
`Execution Level: NORMAL`. NORMAL is the default. Change it explicitly with
`switch to FAST`, `switch to NORMAL`, `switch to HIGH` or `go ultra`.
Preserve it across related follow-ups; unrelated tasks default to NORMAL
unless a standing instruction says otherwise.

| Level | Best use | Verification ceiling | Continuation | Roadmap |
|---|---|---|---|---|
| FAST | Local fix, small implementation | V2 | One coherent bounded package; no mission | Existing changed record only |
| NORMAL (default) | Day-to-day engineering | V3 | One package on standalone execute/resume; explicit mission at most two | Lightweight |
| HIGH | Approved multi-package development | V4 | Authorized continuous mission | Full applicable records |
| ULTRA | Sensitive architecture, audit, release | V4 | Authorized continuous mission | Full plus applicable traceability |

| Optional discovery budget | FAST | NORMAL | HIGH | ULTRA |
|---|---:|---:|---:|---:|
| Question-driven batches | 2 | 4 | 8 | 12 |
| Distinct files | 4 | 10 | 20 | 30 |
| Context bytes | 16 KiB | 64 KiB | 128 KiB | 256 KiB |

These caps apply per activation in FAST/NORMAL and per coherent package
in HIGH/ULTRA. Necessary source, required policies and directly relevant
evidence are not optional context. PRF-009 allows at most two corrective
retries after the initial failure for the same causal blocker per activation,
with new evidence or a concrete correction each time.

**Product progress, not activity.** EXE-009/010 require an implementation
mission to advance the approved product acceptance packages, not invent
new testing, documentation or tooling phases. On resume, reconcile the
existing checkpoint; if only support work changed without an approved
deliverable or concrete blocker removed, treat it as STALLED and move to
the missing implementation or independent eligible package. Do not repeat
an unchanged blocked action. Required acceptance gates still apply.

**Native tooling in consumer projects.** EFF-011/012 forbid agent-authored
Python scripts and inline Python helpers for C++ project work by default,
including temporary testing/generation tools. Reuse existing native C++
targets and CMake/CTest (Qt Test/QML Test as applicable). New tools require
a concrete unmet requirement; approved exceptions and third-party tools
retain their scope. Do not delete unrelated legacy tooling or launch a
bulk migration in place of product development.

**Three independent dimensions:**

| Dimension | Determines |
|---|---|
| Execution intensity (PRF) | Discovery, continuation, reporting and ceremony |
| Engineering profiles (e.g. @ModernCpp, @HighPerformance, @MemorySafe, @QtQuick) | Additive policy selection; applicable mandatory rules still apply |
| Verification V0–V4 | Evidence required by the actual change and claim |

| Gate | Required surface |
|---|---|
| V0 | Documentation/knowledge contract and final diff |
| V1 | Local QML/presentation, affected lint/build/smoke/visual evidence as applicable |
| V2 | Affected production target and relevant tests |
| V3 | Structural/integration change, all affected surfaces |
| V4 | Final product/release gate, clean full build and required acceptance |

A ceiling is not a target: HIGH or ULTRA does not automatically require V4.
If the actual required gate exceeds the current ceiling, disclose the conflict
and obtain an explicit switch before incompatible work. Never substitute a
lower gate or silently escalate. All levels preserve safety, correctness and
authorization. See [PRF-001–010](docs/policy/EXECUTION_PROFILES.md) and
[verification](docs/agent/TESTING_AND_VERIFICATION.md).

## Daily Workflows

After adopting the authority, use short, scoped requests. These examples
assume an established project with the relevant scope approved.

| Conversation command | Effect |
|---|---|
| `switch to FAST` | Bounded fast mode |
| `switch to NORMAL` | Restore practical default |
| `switch to HIGH` | Permit strict authorized missions and V4 |
| `go ultra` | Maximum applicable auditability |
| `execute` | Select approved work according to active intensity |
| `resume` | Reconcile state and recover approved work, within intensity limits |
| `status` | Read-only observed status; no implementation or duplicate builds |

**Fix a local bug**

```text
switch to FAST

Fix the parser failure reproduced by ParseEmptyValue.
Build the affected target and run the relevant regression tests. Stop.
```

**Add an ordinary feature**

```text
Execution Level: NORMAL

Implement the approved transaction filter in the existing reporting module.
Preserve public contracts and verify the affected surface. Stop at acceptance.
```

**Continue an approved roadmap**

```text
switch to HIGH
resume
```

**Recover a stalled development mission**

```text
switch to HIGH

Apply the current approved authority, including EFF-011/012 and EXE-009/010.
Reconcile the existing roadmap/checkpoint against actual product acceptance.
Do not restart completed work or create new administrative phases.
Identify the next missing product behavior or concrete blocker.
Stop generating Python helpers, new test tooling and redundant evidence.
Reuse native C++ and CMake/CTest. Preserve existing unrelated files.
Implement the next eligible approved product package, verify its actual
acceptance and continue within the existing authorized mission and PRF limits.
Report real progress, remaining blockers and NOT VERIFIED layers.
```

**Audit or qualify a final release**

```text
go ultra

Review the approved release scope and verify the final product gate.
Report actual evidence, outstanding blockers and NOT VERIFIED layers.
Do not publish or deploy unless explicitly authorized.
```

A read-only architecture audit remains read-only, even at ULTRA. A subsequent
request to fix findings is a separate implementation authorization. Use
`status` to inspect progress without starting work.

### Agent adapters

| Client | Entry point |
|---|---|
| Codex-compatible skills | [AGENTS.md](AGENTS.md), [.agents/skills](.agents/skills/) |
| Claude Code | [CLAUDE.md](CLAUDE.md), [.claude/commands](.claude/commands/) |
| Gemini CLI | [GEMINI.md](GEMINI.md) |
| GitHub Copilot | [.github/copilot-instructions.md](.github/copilot-instructions.md) |
| Cursor | [.cursor/rules/aimcpp.mdc](.cursor/rules/aimcpp.mdc) |
| Other repository-aware agents | AGENTS.md and the universal prompts |

Use the adapter only when the installed client discovers/supports it;
otherwise use the conversational workflow and read the same authority.
Available skill/command pairs include start-project, implement,
design-architecture, add-module, design-qt-quick-ui, test, review, reflect,
release, audit-policy, enforce-policy and upgrade-policy. See
[workflow inventory](.agents/README.md) and
[adapter guidance](docs/agent/AGENT_ADAPTERS.md). Adapter files do not prove
client behavior.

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
`/start-project`. For GPT or any other repository-aware agent, select one
complete universal prompt below and replace the product name and requirements
placeholders with your actual approved scope. Report the exact authority
revision and files actually read in every case.

FAST is suitable for bounded discovery or an isolated task, not a shortcut
around the V3 gate of a structural project initialization. NORMAL supports
ordinary initialization; HIGH and ULTRA support authorized continuous
missions. These are recommendations, not a fixed lifecycle.

<details>
<summary><strong>FAST</strong> — Bounded concept or isolated first task</summary>

```text
Execution Level: FAST

START PROJECT

Use the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin the exact repository commit SHA. Read AGENTS.md, all
mandatory and applicable policies and routed guides, including
EXECUTION_PROFILES.md and START_PROJECT.md. Report the authority revision
and routed files actually read.

Use the product name and requirements I provide below. If the project name
is missing or ambiguous, ask "What should the project be called?" and stop
before creating files. Do not invent technical identifiers or product scope.
Respect design-only boundaries and existing ownership.

Define the smallest useful named-product concept or explicitly separable
first task, its essential constraints and acceptance criteria. Keep
planning lightweight. Implement only an authorized bounded task whose
required verification is within V0–V2. Do not initialize a structural
CMake/module/product topology that requires V3; request an explicit level
switch first. No continuous mission or new visual roadmap. Report and stop.

Product name: [provide approved name]
Requirements and scope: [provide actual requirements]
```

</details>

<details>
<summary><strong>NORMAL</strong> — Practical project initialization</summary>

```text
Execution Level: NORMAL

START PROJECT

Use the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin the exact repository commit SHA. Read AGENTS.md, all
mandatory and applicable policies and routed guides, including
EXECUTION_PROFILES.md and START_PROJECT.md. Report the authority revision
and routed files actually read.

Use the product name and requirements I provide below. If the project name
is missing or ambiguous, ask "What should the project be called?" and stop
before creating files. Do not invent technical identifiers or product scope.
Respect design-only boundaries and existing ownership.

Establish the essential requirements, architecture, ownership boundaries,
technology choices and acceptance criteria for the approved product.
For multi-package work, maintain a lightweight canonical plan and recovery
pointer. Implement one coherent approved starting package with proportional
V0–V3 verification, then report and stop. Do not claim final release
qualification or start an implicit continuous mission.

Product name: [provide approved name]
Requirements and scope: [provide actual requirements]
```

</details>

<details>
<summary><strong>HIGH</strong> — Architecture and approved continuous development</summary>

```text
Execution Level: HIGH

START PROJECT

Use the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin the exact repository commit SHA. Read AGENTS.md, all
mandatory and applicable policies and routed guides, including
EXECUTION_PROFILES.md and START_PROJECT.md. Report the authority revision
and routed files actually read.

Use the product name and requirements I provide below. If the project name
is missing or ambiguous, ask "What should the project be called?" and stop
before creating files. Do not invent technical identifiers or product scope.
Respect design-only boundaries and existing ownership.

Establish requirements, architecture decisions, module ownership,
dependencies, acceptance criteria and the canonical roadmap/checkpoint
for the approved mission. After the name and implementation scope are
established, implement and verify the eligible coherent packages
continuously under EXE-001–008 and PRF stop conditions. Use the actual
required V0–V4 gate; preserve architecture and record observed evidence.

Product name: [provide approved name]
Requirements and scope: [provide actual requirements]
```

</details>

<details>
<summary><strong>ULTRA</strong> — Critical product development and traceable acceptance</summary>

```text
Execution Level: ULTRA

START PROJECT

Use the latest approved engineering authority from:
https://github.com/thecompez/ai-for-modern-cpp

Resolve and pin the exact repository commit SHA. Read AGENTS.md, all
mandatory and applicable policies and routed guides, including
EXECUTION_PROFILES.md and START_PROJECT.md. Report the authority revision
and routed files actually read.

Use the product name and requirements I provide below. If the project name
is missing or ambiguous, ask "What should the project be called?" and stop
before creating files. Do not invent technical identifiers or product scope.
Respect design-only boundaries and existing ownership.

Establish requirements, quality scenarios, architecture decisions, risk
and dependency gates, ownership and traceable acceptance criteria for
the approved scope. Maintain the canonical roadmap, checkpoint and evidence.
Implement the authorized mission with proportional V0–V4 verification,
independent evidence/review where required and explicit exception rationale.
Do not add speculative features or execute unauthorized release/deployment.
Continue only within PRF/EXE limits and report residual unverified layers.

Product name: [provide approved name]
Requirements and scope: [provide actual requirements]
```

</details>

After the initial adoption, switch intensity without resetting the project's
state. For example, start with NORMAL to define the product and implement
a first package, then use `switch to HIGH` followed by `execute` when the
remaining mission is approved. Use `resume` to recover existing work.

See [`docs/agent/START_PROJECT.md`](docs/agent/START_PROJECT.md) for named
projects, existing repositories, and identifier derivation.

## Engineering Knowledge

Browse by engineering problem rather than loading all guides at once.
The authoritative routing and normative rule families are in
[AGENTS.md](AGENTS.md).

| Area | Decision guides |
|---|---|
| Architecture, modularity, design patterns | [Architecture selection](docs/agent/architecture/ARCHITECTURE_SELECTION.md), [Modules](docs/agent/MODULES.md), [Design patterns](docs/agent/architecture/DESIGN_PATTERNS.md) |
| C++ language, types, aggregates, syntax | [Modern language](docs/agent/MODERN_LANGUAGE.md), [Type selection](docs/agent/TYPE_SELECTION.md), [Data modeling](docs/agent/DATA_MODELING.md), [Source layout](docs/agent/SOURCE_LAYOUT.md) |
| Containers, capacity, memory resources | [Container engineering](docs/agent/containers/README.md), [Inplace vector](docs/agent/containers/INPLACE_VECTOR.md), [Hive](docs/agent/containers/HIVE.md) |
| Safety, lifetime, errors, hardening | [Safety and lifetime](docs/agent/SAFETY_AND_LIFETIME.md), [Errors and resources](docs/agent/ERRORS_AND_RESOURCES.md), [Pre-safety](docs/agent/PRE_SAFETY.md) |
| Performance and modern library | [Performance](docs/agent/PERFORMANCE.md), [SIMD](docs/agent/performance/SIMD.md), [C++20–26 features](docs/agent/CPP20_26_FEATURES.md), [Advanced engineering](docs/agent/ADVANCED_ENGINEERING.md) |
| Qt, GUI, branding, platforms | [Qt Quick](docs/agent/QT_QUICK_UI.md), [Branding](docs/agent/APP_ICONS_AND_BRANDING.md), [Platform boundaries](docs/agent/PLATFORM_BOUNDARIES.md) |
| Build, verification and release | [CMake/toolchains](docs/agent/CMAKE_AND_TOOLCHAINS.md), [Verification](docs/agent/TESTING_AND_VERIFICATION.md), [Production](docs/agent/production/PRODUCTION_ENGINEERING.md) |
| Execution, governance, migration | [Execution discipline](docs/agent/EXECUTION_DISCIPLINE.md), [Agent governance](docs/policy/AGENT_GOVERNANCE.md), [Policy migration](docs/agent/POLICY_MIGRATION.md) |

## Engineering Position

The reference implementation demonstrates and enforces:

- C++26 as the primary path, with modern C++20+ policy for derived work.
- C++ modules by default.
- New projects start with [`import std;`](examples/import-std-starter/README.md)
  on CMake 4.5+, Ninja and qualified toolchains. Required textual headers
  remain allowed; project-owned `.cppm` modules remain mandatory.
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
[`docs/agent/SOURCE_LAYOUT.md`](docs/agent/SOURCE_LAYOUT.md) (SYN-004, SYN-017, SYN-024–SYN-033).
See the [C++23 and C++26 tests](tests/systems_policy_tests.cpp) for compact
states, grouped wire codes, checked flags, derived constants and octet rows.
Review [instrumentation and benchmark evidence](docs/agent/PERFORMANCE.md)
before reporting performance changes.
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
For new projects, copy the [import-first starter](examples/import-std-starter/README.md)
and qualify the promised targets with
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

- This repository's historical reference uses minimal standard headers in
  global module fragments. New projects use the import-first starter.
- Header-based compatibility builds do not need stdlib module metadata.
  Import-first builds need a qualified compiler, standard library, SDK and
  Ninja; neither path uses an experimental CMake gate.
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
