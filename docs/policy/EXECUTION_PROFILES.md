# Canonical Policy — Execution Intensity Profiles

Execution intensity controls work breadth, ceremony, verification ceiling and
automatic continuation; it is not an engineering quality waiver or permission
grant. Engineering policy profiles under profiles/ remain independent additive
rule selectors. Use FOUNDATIONS, VERIFICATION_AND_DELIVERY and AGENT_GOVERNANCE
with this policy.

- **PRF-001** — Declare exactly one active level at the start of every
  agent-authored response (including progress and final responses), using
  `Execution Level: FAST`, `Execution Level: NORMAL`,
  `Execution Level: HIGH`, or `Execution Level: ULTRA`.
  Resolve the level before task discovery. NORMAL is the default when the
  user has not specified a level for the task or an active standing scope.
  An explicit case-insensitive instruction such as "switch to FAST" or
  "go ultra" takes effect immediately within user-authorized scope. Preserve
  the selected level across follow-ups in that scope; do not carry it to
  unrelated tasks without standing authorization. Quoted examples do not
  switch levels. Never silently escalate or downgrade.
- **PRF-002** — All levels MUST read AGENTS.md, this policy, FOUNDATIONS,
  VERIFICATION_AND_DELIVERY, AGENT_GOVERNANCE, and complete applicable
  canonical families (ARCHITECTURE, CPP_ENGINEERING, PLATFORM_AND_BUILD,
  SYSTEM_DESIGN) as routed. Mandatory task-specific guides remain mandatory.
  For FAST/NORMAL load only applicable guides; HIGH/ULTRA additionally load
  cross-surface integration/acceptance and audit guides when applicable.
  Optional discovery MUST answer a concrete unresolved question; unrelated
  families, speculative reviews, repeated unchanged reads and unused guides
  are forbidden at every level. Security, correctness, ownership, user
  authorization, initiation, required product acceptance and evidence never
  become optional because of intensity. CST-001–014 apply across all levels
  whenever constraints, resources or product capacity are introduced, modified
  or reviewed, including SQL-only changes. EFF-011/012 and EXE-009/010 apply
  at every intensity, including HIGH and ULTRA. PRF controls conflicting execution
  defaults in SCP, EFF, EXE and RDM, not these invariants.
- **PRF-003** — FAST is strictly bounded. Maximum verification V2; select
  the actual minimum required V0–V2, reuse compatible evidence and build
  trees. No continuous mission or automatic chaining, even on execute/resume.
  Complete one coherent requested package, not one arbitrary micro-step.
  For existing tracked work update its state/evidence once at handoff when
  materially changed; no new roadmap, dashboard, progress bar or checkpoint
  solely for a bounded fix. Required existing product records remain intact.
  Report outcome, changed surface, actual gate/result and blockers or NOT
  VERIFIED concisely. No optional audit, delegation, benchmark or clean full
  build. Stop at the requested package boundary or a real blocker/budget.
- **PRF-004** — NORMAL is the practical default. Maximum verification V3;
  use V0–V3 according to actual change. Bounded work by default. Standalone
  execute/resume in an established project selects one coherent approved
  package from existing state; no implicit continuous mission. An explicit
  continuous-mission request permits a bounded batch of at most two coherent
  acceptance packages per activation, then checkpoint and stop. A package
  may contain multiple necessary edits/tests; never subdivide or aggregate
  packages merely to game this cap. Do not create visual roadmap ceremony
  for routine fixes; reuse existing roadmap and update affected task/evidence
  once at meaningful handoff. New multi-package approved products retain a
  lightweight canonical plan and recovery pointer. Report scope, verification
  commands/results, relevant limitations and next action if unfinished.
  Optional cross-surface discovery only for concrete coupling/risk;
  delegation only for independently justified scopes under EFF-002/003.
- **PRF-005** — HIGH preserves strict engineering behavior. Maximum V4;
  use the minimum applicable gate and full V4 when required. Continuous
  mission is permitted only under EXE-001 authorization, including standalone
  execute/resume in established context; chain eligible coherent packages
  within approved scope until PRF/EXE termination. Apply full applicable
  roadmap, evidence and checkpoint rules; update at accepted package or
  meaningful state boundary, not every edit/tool call. Report exact evidence,
  verification level, affected surfaces, blockers, delivery and next action.
  Independent delegation is optional only under EFF-002/003; no routine
  duplicate reviewers.
- **PRF-006** — ULTRA permits V4 and authorized continuous execution as HIGH,
  with stricter applicable auditability: record requirement-to-acceptance
  trace, revision/input-bound independent evidence, exception rationale,
  dependency and risk gates, checkpoint and reproducible delivery evidence.
  Load relevant governance, specification/record, audit and migration guides
  for those concerns. Independent review is appropriate when required by risk
  or acceptance and genuinely independent; never invent evidence or require
  recursive agents. No automatic full rebuild or duplicate test merely
  because ULTRA is selected. Stop at accepted mission completion, bounded
  scope, blocker, or resource limit; report residual unverified layers.
- **PRF-007** — Verification ceiling is a maximum, not a target. Classify the
  required level by VER-013–018 before edits when foreseeable; if above the
  active ceiling, do not silently reduce it, skip mandatory safety, claim
  acceptance or begin an incompatible mutation. Explain required level and
  request an explicit switch, or deliver only an explicitly separable
  in-scope subset and report the rest NOT VERIFIED. If discovered after edits,
  preserve work, stop at the safe boundary, report unmet gate and ask for
  the required level. Explicit no-build/no-test instructions still bind;
  affected claims remain NOT VERIFIED. V4 requires HIGH or ULTRA and actual
  release/full-verification scope, not simply a higher intensity.
- **PRF-008** — Cap optional discovery batches and distinct optional context
  reads per activation (FAST/NORMAL) or coherent package (HIGH/ULTRA): FAST 2 batches / 4 files / 16 KiB;
  NORMAL 4 / 10 / 64 KiB; HIGH 8 / 20 / 128 KiB per coherent package;
  ULTRA 12 / 30 / 256 KiB per coherent package. A discovery batch is a
  question-driven search/read pass, not a tool-call count. Count optional
  raw content bytes (or a conservative estimate if unavailable), not tokens.
  Mandatory canonical/routed reads, owning source and directly necessary
  evidence are not optional context; read them completely once, not
  repeatedly. If mandatory work exceeds actual platform/user budget, stop
  affected work and disclose the limitation. Do not bypass limits by
  splitting packages, repeating queries, delegating or relabeling optional
  material as mandatory. Stop discovery earlier once ownership, scope,
  contract and verification path are known. Additional optional discovery
  beyond cap requires explicit user budget authorization or level switch.
- **PRF-009** — Coalesce related edits into the smallest coherent accepted
  package. Do not invent phase IDs, micro-milestones, progress artifacts,
  verification phases or checkpoint-only commits to simulate progress.
  Batch compatible checks once per material change; rerun only the earliest
  invalidated stage and dependent checks after a causal fix. Never poll or
  repeat an unchanged operation as progress. At most two corrective retries
  after the initial failure for the same causal blocker per activation;
  each retry requires new evidence or a concrete causal correction. On
  repetition/no new information stop that branch, record blocker and
  continue independent authorized work only within the active profile.
  Do not reset retry counts through micro-phase splitting or level
  switching. Actual platform/user limits always take precedence.
- **PRF-010** — Apply the profile stop condition before selecting another
  increment, after each required gate and on any switch. Lowering intensity
  pauses further incompatible chaining or optional verification at a safe
  boundary; preserve accepted work, dirty edits, evidence and process
  ownership, without resetting progress or duplicating running builds.
  Raising intensity does not expand scope or grant Git/release authority.
  For FAST/NORMAL do not require a new checkpoint/visual status when no
  tracked product state changes; update existing relevant records at
  handoff, disclose stale derived views, and preserve RDM-002/004 accounting.
  For HIGH/ULTRA retain RDM-001–005 and EXE-002–008 on applicable missions.
  A status request is read-only at every level. No background-work promise.
  A completed bounded request MUST stop regardless of remaining capacity.

## Profile matrix (normative rules above govern)

| Level | Ceiling | Mission | Roadmap | Reporting |
|---|---|---|---|---|
| FAST | V2 | forbidden; one bounded package | existing changed record only | compact evidence and limits |
| NORMAL | V3 | default bounded; explicit mission max two packages | lightweight existing plan/hand-off | commands/results, scope, limits |
| HIGH | V4 | authorized strict EXE loop | full applicable RDM | exact evidence and delivery |
| ULTRA | V4 | authorized strict EXE loop | full RDM + traceability | independent evidence/audit and exceptions |

A profile is a policy for agent decisions, not a runtime scheduler or a
guarantee that a model obeys instructions. Host controls, actual evidence
and independent acceptance remain necessary.
