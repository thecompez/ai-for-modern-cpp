# Canonical Policy — Persistent Engineering Orchestration

ORC governs optional, host-supported coordination across independent execution
sessions. It extends, rather than replaces, EXE, PRF, RDM, EFF, GOV, CHG and
VER. It is neither a scheduler implementation nor a grant of permissions.

- **ORC-001** — Establish persistent missions only with explicit standing
  authorization identifying project/repository, approved release or roadmap
  scope, active HIGH/ULTRA profile, allowed actions, resource budget, supervisor
  and stop/review conditions. Bounded tasks and status requests remain bounded.
  No implicit persistent activation from execute/resume alone.
- **ORC-002** — Verify host capabilities for delegation, session inspection,
  recurring checks or completion triggers, pause/cancel and result retrieval
  before relying on them. Record observed configuration and task identifiers.
  If a capability is missing, use a supported narrower workflow or explicit
  resume; never claim an uncreated schedule or guaranteed uptime.
- **ORC-003** — Reuse the canonical roadmap, execution protocol and checkpoint.
  Persist mission authorization reference, authority revision, repository/ref,
  supervisor, lifecycle status, active task/session identifiers, last observed
  state, blockers, next action and relevant schedule/budget reference. Reconcile
  with Git, process state and evidence rather than trusting stale summaries.
  Keep secrets out of records; do not create redundant trackers.
- **ORC-004** — At each authorized supervision trigger inspect actual active
  sessions, task state and applicable changes. If eligible work is already
  active, do not duplicate it. If an authorized HIGH/ULTRA mission has no
  active eligible work, reconcile completed results and activate the next
  dependency-ready package via EXE. Use supported events or bounded recurring
  checks, not busy polling or repeated unchanged status messages.
- **ORC-005** — Distinguish session completion, interruption, unknown state,
  external blocker, resource pause, owner pause and accepted mission completion.
  Recover from the last verified checkpoint only after verifying ownership
  and actual session state. Unknown is not failed; expired leases or silence
  alone do not establish that a worker exited. Preserve incomplete work.
- **ORC-006** — Make activation idempotent using project, mission, package,
  base revision and existing session/ownership identifiers. Serialize
  overlapping writers or use independent worktrees and build trees under
  GOV-007. Reconcile concurrent supervisor triggers through a host-enforced
  guard when available; otherwise require serialized supervision and do not
  start competing tasks. Never overwrite unrelated work.
- **ORC-007** — Give each delegated worker a self-contained handoff: exact
  project/environment, base revision, pinned policy, approved task and scope,
  owned paths, dependencies, relevant evidence, acceptance gates, budget,
  delivery permissions and result contract. Do not assume inherited chat
  context, tools, credentials, Git permissions or profile.
- **ORC-008** — Respect actual quota, budget, permissions and host limits.
  On failure use causal retries under PRF-009, preserve evidence and avoid
  restarting unchanged blocked work across activations. Use other independent
  eligible work only within standing scope/budget. Resume when a supported
  trigger and verified prerequisites allow; do not bypass limits or incur
  additional costs without approval.
- **ORC-009** — Reconcile worker results and actual diffs against the pinned
  base, acceptance criteria and revision-bound evidence before integration.
  Review changed ownership and CI/gate results under GOV/VER/CHG. Independent
  review is proportional to risk; no fabricated acceptance, duplicate review
  fan-out or automatic push/merge/deployment absent standing authority.
- **ORC-010** — Close the approved mission only after release/phase acceptance
  gates pass or the owner explicitly terminates it; distinguish accepted
  closure from blocked, paused or cancelled outcomes. Maintenance and
  subsequent evolution require approved scope; do not invent work to keep
  the supervisor active. Disable or convert execution triggers to explicitly
  authorized read-only monitoring after closure.
- **ORC-011** — Isolate multiple projects by repository, authority revision,
  mission, environment, checkpoint and resource budget. Coordinate shared
  dependencies through explicit ownership and compatible revisions. Do not
  use one project's authorization for another or duplicate active supervision.
- **ORC-012** — Honor pause, stop and approval boundaries at every trigger.
  Disable future execution triggers when requested, stop new dispatches,
  safely cancel or hand off active work when supported and authorized, and
  preserve accepted evidence. If unable to cancel or inspect a trigger,
  disclose the exact limitation and remaining activity. Report meaningful
  transitions and blockers, not repetitive status. Validate host behavior
  with observed cross-session trials; structural checks do not prove it.

See [the orchestration guide](../agent/PERSISTENT_ORCHESTRATION.md) and
[scenario suite](../../evals/persistent_orchestration.md).
