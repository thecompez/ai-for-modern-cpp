# Canonical Policy — Foundations

## 1. Normative Language And Authority

The words **MUST**, **MUST NOT**, **SHOULD**, **SHOULD NOT**, and **MAY** are
normative.

- **MUST / MUST NOT**: required for acceptance unless a higher-priority human
  instruction explicitly overrides the rule.
- **SHOULD / SHOULD NOT**: the default; deviations require a concrete reason.
- **MAY**: optional and context-dependent.

The canonical policy consists of the rule files under docs/policy/; AGENTS.md is the entry point. Files under `docs/agent/` provide required
task-specific detail. If a detailed guide conflicts with the canonical policy, the policy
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
[`docs/agent/README.md`](../agent/README.md).

---

## 4. Required Agent Loop

Every implementation increment MUST follow this loop. Declare intensity
under PRF-001, then classify bounded task or authorized mission under
PRF-003–006 and EXE-001 before starting. The active profile defines
mission termination:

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
Authorized mission: checkpoint, deliver if authorized, chain only within PRF/EXE limits
```

- **SCP-001** — Agents MUST inspect before editing and MUST NOT guess project
  behavior.
- **SCP-002** — Agents MUST preserve unrelated human changes in a dirty working
  tree.
- **SCP-003** — Agents MUST make the smallest coherent change that fully solves
  the request, prioritizing actual product behavior under EXE-009/010 and
  coalescing related edits into a coherent acceptance package
  under PRF-009; no artificial micro-phases.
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

### Execution Intensity

Apply [EXECUTION_PROFILES](EXECUTION_PROFILES.md) (PRF-001–010) for every task.
NORMAL is the default. Intensity takes precedence over conflicting SCP/EFF/
EXE/RDM execution defaults, but does not waive required safety, user scope,
verification or acceptance. Enforce discovery/retry budgets and stop at the
profile boundary. Do not silently switch level or downgrade a required gate.

- **EFF-001** — A single-agent workflow is the default for implementation,
  debugging, UI work, build diagnosis, testing, and review.
- **EFF-002** — Agents MUST NOT create subagents, parallel reviewers, or
  delegated investigations for routine scoped work. Delegation requires
  genuinely independent scopes whose parallel execution materially improves the
  result and the active profile permits it (PRF-003–006).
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
  change surface, and verification path are known or PRF-008 discovery budget
  is exhausted; report missing required context instead of guessing.
- **EFF-008** — Agents MUST NOT perform opportunistic refactoring, unrelated
  cleanup, speculative redesign, or broad review during a scoped task.
- **EFF-009** — A compatible configured build tree SHOULD be reused for
  incremental verification. Clean configuration is reserved for changes that
  invalidate build-system/toolchain state or for the final product gate.
- **EFF-010** — Once an explicitly bounded task is implemented, the required
  verification level passes, and the final diff is reviewed, the agent MUST
  stop instead of continuing exploratory or cosmetic work. For a continuous
  mission this is an increment boundary, not a termination condition only
  while PRF permits chaining; apply EXE-001 through EXE-008 within the
  active profile's package, retry and stop limits.

- **EFF-011** — In C++ consumer projects as well as this knowledge repository,
  use the existing native C++ test/tool targets and CMake/CTest integration.
  Agents MUST NOT introduce, generate, extend or invoke agent-authored Python
  scripts, inline Python programs, pytest suites, Python-based generators,
  or new Python runtime dependencies for C++ implementation, verification,
  code generation, diagnostics, migration or housekeeping, including temporary
  helpers outside scripts/. Use existing commands, CMake/CTest, native C++
  (Qt Test/QML Test where applicable), or an existing approved thin platform
  launcher. Do not disguise substantial tooling as shell or CMake scripts.
  A new reusable native tool is justified only by a concrete requirement
  not met by existing facilities; avoid creating a tool for a one-off check.
  A separately approved Python product/component or a specifically approved
  exception is outside this prohibition only within its documented scope.
  Existing third-party tooling and approved external tool runtimes may be
  used as supplied; this rule governs agent-authored project tooling.
- **EFF-012** — When unauthorized agent-generated scripts already exist,
  identify affected consumers and actual responsibilities from the current
  diff/ownership. Do not expand or depend on them for new work. Reuse an
  existing native equivalent, or replace only the necessary owned behavior
  within authorized scope and verify parity before removing obsolete files.
  Preserve unrelated human work, required legacy integrations and approved
  third-party dependencies. Do not initiate a repository-wide script rewrite
  instead of the current product mission; report remaining migration needs.

### Continuous Mission Execution

- **EXE-001** — Distinguish bounded tasks from continuous missions. A standalone
  case-insensitive `execute` or `resume` in an established project context,
  or an explicit broad implementation/continuation request for the approved
  roadmap, activates continuous execution only as permitted by PRF-003–006.
  FAST is bounded; NORMAL standalone commands select one approved package,
  explicit NORMAL mission batches cap at two; HIGH/ULTRA retain the strict
  mission loop. Quoted examples, read-only review,
  and narrow requests MUST NOT implicitly activate or expand the mission.
  Preserve `INI-001` through `INI-004`, user scope and higher-priority limits.
- **EXE-002** — Use the project's canonical roadmap, dependency graph and
  acceptance gates for authorized missions; establish or reuse the
  intensity-appropriate execution protocol and checkpoint under PRF in
  the consumer repository. Default paths are
  `docs/ROADMAP.md`, `docs/EXECUTION_PROTOCOL.md`, and
  `docs/EXECUTION_STATE.md`; reuse equivalent existing owners. Never duplicate
  progress registers, invent approved scope, or treat this knowledge repository
  as the consumer project's product backlog.
- **EXE-003** — `execute` activates approved work subject to PRF-003–006
  without resetting progress. `resume` recovers the checkpoint and reconciles it with current
  Git, working tree, actual evidence and active process ownership. Missing or
  stale checkpoints MUST be reconstructed from available evidence rather than
  restarting completed work or requiring the original prompt. Do not guess
  the project when context is ambiguous. Apply the current intensity;
  a switch does not reset progress.
- **EXE-004** — Select the highest-priority dependency-ready coherent increment;
  inspect owners, implement, verify, repair, review, record evidence and
  checkpoint, deliver under `CHG-001` through `CHG-004`, then immediately
  select the next eligible increment, package, phase or release gate only
  while PRF permits chaining. Successful build, test, commit, push, milestone,
  progress message or completed package MUST NOT end an authorized HIGH/ULTRA
  mission by itself; NORMAL stops at its bounded batch limit. Do not ask for routine
  continuation or approval between eligible increments.
- **EXE-005** — For applicable tracked missions under PRF, maintain a durable,
  evidence-linked checkpoint at meaningful
  boundaries and before yielding when possible: observed revision/branch,
  active scope and task, working-tree/delivery state, accepted evidence,
  unresolved blockers, active process identifiers if available, and the exact
  next executable action. Protect unrelated work, secrets and concurrent
  ownership; use atomic persistence where supported. Do not invent evidence.
- **EXE-006** — Bound retries under PRF-009; diagnose causal failures, rerun invalidated gates,
  and continue independent eligible work when a dependency is genuinely
  blocked. Never bypass acceptance or weaken tests. Keep verification levels,
  risk gates and release qualification independent of task counts. Neither
  command grants new production, destructive, publishing or Git permissions;
  `SEC-*` and `CHG-*` still apply. Delivery is only performed when authorized.
- **EXE-007** — Terminate only on completion of the authorized mission, explicit
  pause/stop, profile boundary (PRF-003–010) or bounded-scope completion,
  no remaining eligible independent work, or an actual execution/resource/permission/safety/time-budget limit.
  Persist the recovery point where possible; otherwise report what is known.
  A repository contract cannot create another session or extend platform limits.
- **EXE-008** — Keep required progress notifications concise and non-blocking;
  continue work after intermediate updates. At actual termination report
  observed accepted increments, revision/delivery status, verification and
  unverified gates, blockers and exact next action. Never promise background
  execution or autonomous restart without a supported mechanism.

- **EXE-009** — Product progress takes priority over support activity in
  every implementation mission and at every intensity. Select the next
  approved dependency-ready acceptance package from the canonical roadmap,
  not a new administrative, testing or tooling backlog. Identify its
  outstanding product behavior/contract and the concrete implementation
  change needed before starting. Implement the missing product behavior
  first (or use the directly necessary failing regression test first);
  verification, documentation and tools exist to establish that package's
  acceptance, not replace it. Close the package/phase only when its original
  criteria actually pass. A test-only, documentation-only, tooling-only
  or infrastructure package counts as product progress only if explicitly
  approved as a deliverable or if it demonstrably removes a named dependency
  or acceptance blocker; the latter does not by itself close the dependent
  product package. Never count commands, commits, files, test counts,
  checkpoints, synthetic subphases or regenerated evidence as phase progress.
  After the required gate passes, immediately advance eligible product work
  within PRF limits instead of expanding verification or documentation.
- **EXE-010** — On each package selection, resume and handoff compare the
  outstanding acceptance criteria, observed product/evidence delta, previous
  blocker and next action against the existing checkpoint. If the last
  increment/activation changed only support artifacts without satisfying an
  approved deliverable, removing a concrete blocker or making a necessary
  implementation change, classify it as STALLED (not progress). Reconcile
  once, select a concrete missing implementation action or the next
  dependency-ready approved product package, and proceed within PRF limits.
  If work is genuinely blocked, record the exact prerequisite and affected
  criteria. Do not repeat an unchanged blocked action across resumes without
  new evidence, changed inputs or authorization; do not reset PRF-009 retry
  history by reopening the same blocker. Continue independent eligible work
  when authorized; if none exists, stop with the real blocker. Keep the
  existing checkpoint concise; no additional tracker, tool, metric or
  checkpoint-only commit is required. Explicit review, testing, documentation
  or tooling tasks remain valid bounded deliverables in their own right.

### Roadmap and Visual Development Status

- **RDM-001** — Apply PRF-003–006/010: approved HIGH/ULTRA product missions
  MUST establish or reuse
  a canonical project roadmap and a readable visual status overview, linked
  from the project README and agent instructions. Default owner is
  `docs/ROADMAP.md`; a separate `docs/STATUS.md` MAY be a derived view, never
  a competing source of truth. Apply this to existing projects when adopting
  continuous governance. FAST bounded fixes need no new roadmap; NORMAL
  multi-package products use a lightweight canonical plan and recovery pointer.
  Do not create project files before INI-* permits it.
- **RDM-002** — Record stable phase/package IDs, approved scope, dependencies,
  priorities, acceptance criteria, evidence and explicit state. Distinguish
  planned, ready, in progress, blocked, implemented but unverified, verified,
  and deferred/out-of-scope work. Never delete or renumber accepted baseline
  IDs to manufacture progress. Record approved scope changes and preserve
  separate baseline versus added/removed scope accounting.
- **RDM-003** — For HIGH/ULTRA applicable missions or explicitly requested
  visual reporting, show overall and per-phase verified/total counts, percentage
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
- **RDM-005** — In HIGH/ULTRA applicable missions update canonical task state
  and derived visual status at every accepted package, meaningful scope/state
  transition and before yielding when possible;
  FAST/NORMAL update affected existing records at handoff if materially changed;
  no automatic diagram regeneration or checkpoint-only commits. For tracked work,
  synchronize checkpoint and evidence, and validate counts, IDs, dependencies,
  links and rendering. Standalone `status` in an established project is a
  read-only snapshot request, not a new implementation or deployment request.
  Report stale/unavailable data explicitly; do not interrupt an active owner
  or mutate files merely to answer status.

See `docs/agent/EXECUTION_DISCIPLINE.md` and
`docs/agent/ROADMAP_AND_STATUS.md`.

---
