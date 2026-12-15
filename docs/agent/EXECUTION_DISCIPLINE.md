# Execution And Resource Discipline

Use this guide to keep agentic engineering focused, economical, and verifiable.
Canonical rules: `EFF-*`, `EXE-*`, `SCP-*`, and `VER-013` through `VER-018`.

The objective is not to minimize verification. It is to spend investigation,
context, commands, and parallelism only where they increase confidence in the
requested change.

## Execution Intensity

Apply [EXECUTION_PROFILES](../policy/EXECUTION_PROFILES.md) (PRF-001–010)
before discovery. Declare the active level at the beginning of every response.
FAST is bounded (V2 ceiling); NORMAL defaults to bounded (V3 ceiling),
standalone execute/resume selects one coherent package, and an explicitly
requested mission permits at most two packages per activation. HIGH/ULTRA
allow authorized continuous missions and V4. Required verification above the
ceiling blocks affected work until the user explicitly switches; never fake
acceptance. Honor switches without resetting evidence or scope. Use PRF-008
optional discovery budgets and PRF-009 causal retry limits; stop earlier
when enough evidence exists. Do not fragment packages to meet caps.

## Default Execution Shape

```text
One agent
  -> targeted repository search
  -> owning subsystem
  -> routed guides only
  -> smallest coherent edit
  -> adaptive verification
  -> final diff
  -> exact evidence
  -> stop bounded task / transition only if profile permits
```

A routine bug fix, UI adjustment, focused refactor, or build diagnosis should not
become a repository-wide audit merely because the agent has permission to read
or run more tools.

## Product progress before support work

EXE-009/010 apply at all intensities. At selection and resume identify the
current approved package, missing behavior, directly necessary change and
acceptance gate. Implement that behavior; a failing regression test may
precede the fix. After the required gate passes, advance to the next eligible
product package within PRF. Do not create testing, backup, documentation or
tooling workstreams simply because they are easier to finish.

If only support artifacts changed without an approved deliverable, a named
blocker removed or necessary implementation progress, report STALLED. Reconcile
once against current source and acceptance evidence, choose a concrete missing
implementation action, or record the blocker and select independent approved
work. Repeated resume must not restart an unchanged blocked action. Reuse the
existing checkpoint and its blocker/next-action record; do not create another
tracker or log for this check. Test-only or documentation-only user requests
remain valid bounded work. An approved backup/restore qualification can be
necessary once; unchanged successful qualification is not a new deliverable.

## Native tooling

EFF-011/012 also bind C++ consumer projects. Reuse existing commands and native
C++ targets, CMake/CTest, or Qt Test/QML Test. Do not generate Python files or
inline Python helpers for C++ product tasks, even temporarily; do not replace
Python proliferation with large shell/CMake helpers. A new reusable native
tool requires a concrete unmet requirement. Existing approved Python
components or third-party tools remain scoped exceptions. Do not stop product
development for a speculative bulk script migration.

## Single-Agent Default

Use one agent unless the task contains genuinely independent workstreams.
Parallel delegation is justified only when all of these are true:

1. The scopes can be described independently without overlapping ownership.
2. Each scope has a bounded file/subsystem surface and a concrete question.
3. Results can be reconciled without repeating the same repository discovery.
4. Parallel execution materially reduces completion time or resolves distinct
   platform/toolchain evidence that one environment cannot provide.

Good delegation examples:

- independent macOS and Windows platform adapters after the shared contract is
  already established;
- two unrelated GitHub issues explicitly requested together;
- an isolated security review while another agent performs a separate migration
  plan, when both are explicitly requested.

Bad delegation examples:

- separate `review startup`, `review routing`, `review UI`, and `review tests`
  workers for one small diff;
- multiple agents reading the same `AGENTS.md`, guides, and source tree;
- recursive reviewer-of-reviewer chains;
- launching a subagent merely to confirm a conclusion already supported by
  local evidence.

## Discovery Budget

Discovery is question-driven. Prefer this order:

1. Inspect the current diff and working tree.
2. Search for the symbol, component, target, issue identifier, or error text.
3. Open the owning source and directly coupled tests/configuration.
4. Route to only the guides required by the touched concerns.
5. Stop discovery when ownership, contract, change surface, and verification
   path are known.

Do not recursively browse directories because they exist. Exclude generated
sources, build directories, vendored dependencies, caches, package outputs, and
third-party trees unless a concrete error points there.

Within one task, do not reread an unchanged guide or large source file unless a
new question requires context that was not already obtained.

## External Research

Repository-local evidence wins for repository behavior. Use external research
only for facts that can change outside the repository, such as:

- current framework/toolchain documentation;
- an external API or protocol contract;
- platform behavior not documented in the repository;
- a dependency regression or compatibility question that local evidence cannot
  resolve.

Do not search the web for ordinary symbol discovery, internal architecture,
local tests, or code that is already present in the repository.

## Build-Tree Reuse

A clean build is evidence, but it is not the only valid evidence.

Reuse a configured build tree when all relevant inputs remain compatible:

- same compiler and standard library;
- same generator;
- same CMake/toolchain configuration;
- no change that invalidates module scanning or target topology;
- requested product surface is enabled in that tree.

Use a fresh or clean configure when changing toolchains, CMake graph inputs,
module topology, generated registration/resource topology, or when performing a
`V4` final gate.

## Failure Rerun Rule

Rerun the earliest stage invalidated by the fix, not the entire pipeline by
habit.

| Failure/fix | Resume from |
|---|---|
| C++ source compile error; CMake graph unchanged | affected build target |
| QML syntax/property/layout fix; registration graph unchanged | relevant lint/affected Qt target, then smoke |
| Test expectation/body only | affected target if needed, then affected tests |
| Link dependency or target registration change | configure if graph changed, then affected build |
| CMake/toolchain/module-scanning change | configure |
| Release/final artifact | clean `V4` gate |

If a later failure reveals that the assumed scope was too narrow, escalate the
required verification level and record why. If it exceeds the active
intensity ceiling, follow PRF-007 rather than switching silently.

## Continuous Mission Mode

The unit of delivery is a coherent acceptance package. The unit of execution
is bounded work or an approved mission limited by PRF-003–010. A mission is
an outer loop around the bounded implementation/verification loop above, not a reason to relax verification or expand a narrow request.

| Input in an established project context | Meaning |
|---|---|
| `execute` | Reconcile progress; one package at FAST/NORMAL, authorized mission at HIGH/ULTRA. |
| `resume` | Recover existing state; same profile limits as execute. |
| Explicit broad roadmap implementation | FAST one package; NORMAL max two; HIGH/ULTRA continuous within approved scope. |
| Explicit bounded fix, review, or test | Scoped work; stop at that scope. |
| Quoted command or explanation | No activation. |

Treat standalone commands case-insensitively after trimming whitespace. If
the project is not identifiable, resolve it through read-only context or ask
one necessary question. Do not bypass the project-name gate. The source of
engineering rules is the pinned knowledge revision, not the product roadmap.

### Bootstrap and persistent state

For authorized HIGH/ULTRA missions with new named, approved product
implementation, create or reuse a canonical roadmap, execution protocol, and execution checkpoint in the product
repository. Use `docs/ROADMAP.md`, `docs/EXECUTION_PROTOCOL.md` and
`docs/EXECUTION_STATE.md` only when equivalent documents do not exist.
The product's AGENTS.md (and agent-specific adapters if applicable) routes to
this guide and the product documents. Apply RDM-001 through RDM-005 in
[ROADMAP_AND_STATUS.md](ROADMAP_AND_STATUS.md) to make progress visible and
keep the derived overview in sync. Record the exact knowledge revision,
approved scope, stable task IDs, dependencies, priorities, acceptance
conditions, and any standing Git/verification policy. Do not copy the entire
upstream contract or invent product requirements, production permissions,
or a delivery policy. If the user only requests design, respect that scope.

```mermaid
flowchart TD
    A[Recover and reconcile state] --> B{Eligible work?}
    B -->|Yes| C[Select and implement coherent increment]
    C --> D[Adaptive verification and review]
    D -->|Recoverable failure| E[Diagnose and correct]
    E --> C
    D -->|Verified| F[Record evidence and next action]
    F --> G[Deliver if authorized]
    D -->|External blocker| H[Record blocker and affected dependencies]
    G --> I{Actual termination condition?}
    H --> I
    I -->|No| A
    I -->|Yes| J[Consolidated handoff]
    B -->|None| J
```

FAST/NORMAL reuse existing records; NORMAL new multi-package products need
only a lightweight canonical plan and recovery pointer. No new tracker or
visual regeneration for a bounded fix. The diagram above applies only while
PRF permits chaining.

### Dependency selection and recovery

1. Reconcile the checkpoint with Git revision, dirty changes, current
   roadmap, test artifacts, build tree, and process sessions. Reuse evidence
   only when its source and inputs remain compatible. Do not claim a
   historical test qualified new code.
2. Pick the highest-priority eligible task with satisfied dependencies and
   explicit acceptance criteria. Split only when an independently valuable
   acceptance boundary requires it; coalesce tightly coupled edits/tests.
   Do not mark the parent accepted until all required evidence exists.
3. Apply the inner loop and its V0–V4 verification level. Fix the first causal
   failure, rerun from the earliest invalidated stage, and bound retries.
4. Update affected canonical evidence and recovery state under RDM-005
   and PRF-010; full visual maintenance is for HIGH/ULTRA applicable missions.
   If Git delivery is authorized,
   verify effective Git identity under CHG-005 before committing the coherent
   accepted increment, then verify resulting metadata before push. Otherwise
   preserve local changes and honestly record that delivery was not authorized.
   No routine force-push, unrelated staging, or artificial checkpoint-only commits.
5. Check PRF stop conditions before choosing the next eligible increment.
   HIGH/ULTRA authorized missions continue immediately; NORMAL stops at its
   package/batch cap and FAST never chains. Record blocked dependencies and
   continue independent work only within the active profile. A progress
   message or successful gate alone does not end an authorized strict mission.

Example (authorized HIGH/ULTRA mission): task A (persistence) depends on a missing authorized test database;
task B (pure domain behavior) is independent; task C depends on A. Mark A
blocked with the exact missing prerequisite, keep C blocked, and implement
and verify B. Do not invent database credentials, bypass A, or stop while B
remains eligible.

### Checkpoint example

Use the existing product checkpoint format if it already exists. A minimal
Markdown record (illustrative values, not actual evidence):

```text
Mission: approved product roadmap
Observed revision: <actual SHA>; branch: <actual branch>
Authority revision: <pinned knowledge SHA>
Last accepted: TASK-01 / evidence reference
Active: TASK-02 / next coherent slice
Working tree: actual changed paths and ownership
Verification: command, tested revision/input, observed result or NOT VERIFIED
Delivery: not authorized | pending | actual commit and remote confirmation
Active sessions: ID, owner, last status; none if unavailable
Blocked: task, missing prerequisite, affected dependents
Next action: exact file/target/command or decision to perform
```

Keep the pointer free of credentials, tokens and private logs. Do not embed
a commit's own hash in the content of that commit. Persist at meaningful
boundaries before delivery, and update actual observed Git state on resume.
If interrupted before checkpointing, reconstruct from current Git, source,
process ownership and evidence. Do not duplicate live builds or concurrent
edits to the same files or build tree. A stale pointer never overrides facts.

### Mission termination

Terminate when the active profile's limit is reached, the approved mission
is complete, the owner explicitly pauses/stops, the bounded request is complete, all remaining eligible work is
blocked, or an actual platform, resource, permission, safety, or explicit
budget constraint prevents useful progress. Before yielding, checkpoint if
possible and report exact observed evidence, limitations and next action.
A repository rule cannot keep an unavailable model executing, launch another
session by itself or authorize background work. A later `resume` recovers
the same mission without the long prompt.
For an explicitly authorized cross-session mission, a supported host may
reactivate this loop under [ORC](../policy/PERSISTENT_ORCHESTRATION.md) and
[Persistent Engineering Orchestration](PERSISTENT_ORCHESTRATION.md). A session
termination is not a mission cancellation; no rule grants background authority.

## Stop Conditions

For a bounded task (or an inner increment in continuous mode), finish the
local verification/review when all are true:

- requested behavior is implemented;
- no unrelated human work was disturbed;
- the selected verification gate passed, or unavailable stages are explicitly
  `NOT VERIFIED`;
- the final diff was inspected;
- known limitations are reported.

Do not continue into unrelated cleanup, redesign, benchmarking, documentation,
web research, or additional review merely because time or tool access remains.
In continuous mode, these conditions finish the increment, not the approved
mission only while PRF permits; select the next eligible task under EXE-004
within that limit.
