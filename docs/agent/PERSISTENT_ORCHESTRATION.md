# Persistent Engineering Orchestration

Canonical rules: ORC-001–012. Apply EXE, PRF, GOV, RDM, EFF and CHG unchanged.
Use this guide only when persistent cross-session execution is explicitly
authorized. Prefer native host tasks/triggers; do not introduce scripts,
daemons, cron, dependencies or a new product subsystem simply to keep running.

## Roles and setup

The owner approves a finite release scope, profile, permissions and budget.
A supervisor maintains the existing task graph and coordinates eligible
workers. Workers implement and validate coherent packages. The repository
owns acceptance, the checkpoint and the pinned policy; the host owns actual
task status, schedule and cancellation controls.

Before activating, reconcile the repository and existing mission, verify
the host supports task start/inspection, retrieval and recurring checks or
completion events, then record the observed supervisor/trigger IDs. Do not
register a second active supervisor. Use a single worker by default.
Keep existing project record formats; extend the existing execution protocol
and checkpoint only as needed. Structured checkpoint v1 remains valid; its
optional session field can reference host records. Do not put arbitrary
fields into a strict schema; keep supplementary authorization and supervision
details in the existing protocol when using v1.

## Trigger decision table

| Observed state | Supervisor action |
|---|---|
| Owner paused, cancelled, scope expired | No dispatch; disable/hold execution triggers, reconcile active work |
| Worker active | Observe; no duplicate start |
| Worker state unknown | Resolve actual ownership/status; do not restart overlapping work |
| Worker completed | Inspect result/diff/evidence; integrate only if authorized and accepted |
| Worker interrupted, confirmed no active owner | Reconcile dirty state and checkpoint; recover eligible work |
| Task blocked | Record exact prerequisite and affected dependents; choose independent eligible work |
| Quota or budget exhausted | Checkpoint and pause; use permitted trigger after verified availability |
| No active worker, eligible task | Dispatch one coherent package under HIGH/ULTRA |
| All required gates passed | Record accepted closure; disable execution trigger unless new scope is approved |
| No eligible work, unmet gates | Report blocked mission; wait for changed prerequisites, not repeated retries |

Completion notifications may trigger the next check if supported; otherwise
use an explicitly authorized recurring check. Choose cadence according to
task duration, cost and host support; an hourly check is an example, not a
guaranteed scheduling interval. A recurring check is a bounded operation,
not an instruction to keep a process alive forever.

## Durable handoff

Reuse the canonical product execution protocol/checkpoint under EXE-002/005.
At meaningful transitions capture mission ID, authorized scope/profile and
review/stop conditions, exact policy SHA, repo/ref/base, task ID, owner and
session reference, observed task status and time, trigger reference if
available, accepted evidence, blocker/next action and delivery permission.
Store only non-secret references. Keep existing roadmap IDs and accounting.
On each activation use actual repository and host state, not a stale report.

A worker receives the same bounded scope, policy pin, base revision, owned
paths, acceptance criteria and delivery authority. Its output includes
changed paths/diff, actual commands/results, unverified gates and next action.
The supervisor evaluates actual evidence and starts the next eligible package
only after ownership is resolved. It must not label a failed or unavailable
gate as passed.

## Validation and exit

Check one bounded read-only discovery, one authorized package, a second
session that recovers its checkpoint without duplicate work, a simulated or
real blocked package with independent work, and a pause/cancel negative case.
Record observed host identifiers, actual transitions and evidence. Do not
manufacture an interruption by destroying user work. If the trial is not run,
mark runtime compatibility NOT VERIFIED. See [ORC scenarios](../../evals/persistent_orchestration.md).

Platform adapter: [OpenAI Dot](orchestration/OPENAI_DOT.md).
