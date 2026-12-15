# Roadmap And Visual Development Status

Canonical rules: RDM-001 through RDM-005, EXE-002 through EXE-008 and
CHG-005 for delivery. The objective is a readable, evidence-driven overview
of the actual development state, not decorative completion claims.

## Intensity-aware maintenance

PRF-003–006/010 in [EXECUTION_PROFILES](../policy/EXECUTION_PROFILES.md)
govern ceremony. FAST: no new roadmap or visual status for a bounded fix;
update materially affected existing records once at handoff. NORMAL: light
canonical plan for new multi-package work, affected record and recovery
pointer at handoff; no automatic charts or per-edit updates. HIGH/ULTRA:
full applicable roadmap/visual lifecycle, plus ULTRA traceability. Never
hide stale evidence, alter scope accounting or report invented progress.
Explicit visual/status requests remain supported and status is read-only.

## Ownership and bootstrap

For applicable HIGH/ULTRA missions with approved implementation scope,
establish or reuse the canonical roadmap (normally `docs/ROADMAP.md`) and link it from
README and AGENTS.md. Use the existing phase IDs, acceptance criteria and
evidence. An optional `docs/STATUS.md` or generated dashboard is a derived
view, never a second writable backlog. The execution checkpoint owns the
next action and recovery information; link it rather than copying history.
Keep the authoritative roadmap in the consuming project, not this knowledge
repository. A design-only request or unresolved project-name gate does
not authorize project creation.

## Product acceptance and stalled work

Under EXE-009/010, compare the observed implementation and evidence delta with
the original package acceptance. Distinguish implemented behavior, newly
verified acceptance, concrete dependency removal and support-only activity.
A passing duplicate test, more scripts, updated documentation or commits
alone do not increase product coverage. Report STALLED when support-only work
does not meet the approved deliverable or remove a named blocker; reuse the
existing next-action/blocker fields, not a new status register. Preserve
accepted baseline IDs and evidence. Reopen only on actual invalidation.

## Canonical task model

A Markdown table or a structured source may be used. Each phase and tracked
package has a stable ID; each package has an owner/scope, dependencies,
priority, acceptance criteria, current state, evidence reference and blocker
reason when relevant. Use explicitly approved scope and document the rationale
for additions, deferrals, removals, reweighting and changes to acceptance.
Keep stable original/baseline metrics distinct from added scope; historical
IDs and evidence remain traceable. Reject missing dependency targets and
dependency cycles; never silently renumber or erase unfinished work.

| State | Meaning |
|---|---|
| Planned | Approved work, not yet dependency-ready or selected. |
| Ready | Prerequisites satisfied; eligible for implementation. |
| In progress | Implementation or corrective work is active. |
| Blocked | A concrete missing prerequisite prevents progress. |
| Implemented / unverified | Source exists; required acceptance is pending, failed or unavailable. |
| Verified | All acceptance conditions for this exact tracked unit are met by applicable evidence. |
| Deferred / out of scope | Explicitly deferred or excluded by the owner; preserve the reason and baseline accounting. |

A blocked task records its blocker, affected dependents and safe next action.
A phase is not complete until every required unit and its phase exit gate
pass. If evidence is invalidated by a regression or changed inputs, reopen
the affected unit and recompute the overview; preserve the historical record.
Do not treat a source gate, successful build, old test, or partial child
slice as complete parent acceptance.

## Progress calculation

For an unweighted package-coverage metric:

```text
N = number of approved in-scope tracked acceptance packages
V = number of those packages whose acceptance is verified
coverage = 100 * V / N, when N > 0
```

Do not mix phases, parents, children, acceptance checks and delivery commits
in a single denominator. Select one non-overlapping counting level. Each
package contributes at most once. Planned, ready, in progress, blocked and
implemented/unverified are included in N but not V. Explicitly excluded scope
is disclosed separately; if scope changes, retain the original baseline
counter or show the revised denominator and its change record. Independent
security, platform and release gates are visible even if outside N.

If N is zero or unknown, use N/A or unknown, not 0% or 100%. For a weighted
metric, weights and their meaning must be approved before use; disclose the
sum and basis, and distinguish it from acceptance-package coverage. Never
infer schedule, effort, elapsed time or product readiness from counts. Do not
round an incomplete metric to 100%. Render numeric labels even when bars
are also present.

When a visual overview is required or requested, use a simple deterministic text bar (e.g. 10 equal cells, filled cells
floor(10*V/N), full bar only at V=N), plus the exact count and percentage.
For N=0/unknown use a dash with a readable label, not a filled bar. Use
consistent rounding and keep counts authoritative.

## Worked visual roadmap example

The following is **illustrative**, not the status of this repository.
Assume the original approved scope is ten distinct acceptance packages,
three verified, and the release gate is tracked separately.

### At a glance

| Phase | Verified / total | Coverage | State |
|---|---:|---|---|
| P01 · Foundation | 2/2 | 100% `██████████` | Verified |
| P02 · Services | 1/4 | 25% `██░░░░░░░░` | In progress |
| P03 · Product | 0/3 | 0% `░░░░░░░░░░` | Planned |
| P04 · Distribution | 0/1 | 0% `░░░░░░░░░░` | Planned |
| **Overall** | **3/10** | **30%** `███░░░░░░░` | In progress |

```mermaid
flowchart TD
    A["P01 Foundation: verified 2/2"] --> B["P02 Services: in progress 1/4"]
    B --> C["P03 Product: planned 0/3"]
    C --> D["P04 Distribution: planned 0/1"]
    D --> E["Release gate: not verified"]
    classDef verified fill:#DDF3E6,stroke:#23834A,color:#143D29
    classDef active fill:#FFF0D4,stroke:#B7791F,color:#62420C
    classDef planned fill:#F1F3F5,stroke:#7B8490,color:#303844
    class A verified
    class B active
    class C,D,E planned
```

Text fallback: P01 → P02 → P03 → P04 → independent release gate.
The words and counts are authoritative, not colors.

Active: P02-02; next: verify the service transaction against the isolated
fixture. Blocked: P02-03 (fixture unavailable in this example).
Last observed revision/evidence: actual SHA and command/report link in a
real project, not an invented hash. Release readiness: NOT VERIFIED.
Scope: original ten packages; no additions or exclusions in this example.

An illustrative canonical record for P02:

| ID | Depends on | State | Acceptance / evidence |
|---|---|---|---|
| P02-01 | P01 | Verified | Service contract; applicable evidence link |
| P02-02 | P02-01 | In progress | Transaction and rollback tests |
| P02-03 | P02-01 | Blocked | Isolated fixture; blocker and next action |
| P02-04 | P02-02, P02-03 | Planned | End-to-end service acceptance |

Keep complete records for all phases in the actual project. The overview
is derived from them; a partial example table is not a second source.

## Presentation and visual quality

Use GitHub-compatible Markdown, short labels, clear headings, concise rows,
consistent progress-bar lengths and stable IDs. Include a dependency diagram
using Mermaid or an equivalent supported renderer, with an accessible
text/table fallback. Prefer top-to-bottom flow and simple edges; split very
large graphs by phase rather than overlapping labels. Use explicit
foreground/background contrast for diagram states, no color-only meaning,
and avoid excessively wide tables, crowded geometry, or unreadable small
text. No external badges, service dependencies or stale decorative charts
are required. Where a visual claim is made, inspect rendered output in
representative narrow/wide and light/dark contexts when available; disclose
unverified rendering. A lexical check cannot prove visual quality.

## Update and validation lifecycle

For applicable HIGH/ULTRA missions, at each accepted package or meaningful
scope/state transition, and before yielding when possible, update the canonical
task record and evidence, recompute the
overview, reconcile the checkpoint and validate before authorized delivery.
Use deterministic generation/checking when the project size warrants it;
do not introduce a runtime dependency just to show progress. Verify:

- unique stable IDs, no dangling dependencies or cycles;
- phase and aggregate counts match canonical in-scope records;
- no impossible percentages, false 100%, double counting, or silent scope drift;
- every verified unit has appropriate revision/input-bound evidence;
- phase exit and release/platform/security gates remain independently visible;
- valid links and diagram syntax, readable labels and text fallback;
- checkpoint active task and next action agree with observed state;
- actual commit author/committer under CHG-005 if delivery is authorized.

If a derived view is stale, do not call it current. The standalone
`status` command in an established project is read-only: inspect current
Git, the canonical roadmap, checkpoint and available evidence/process
state; return a compact snapshot (visual when requested or required by
intensity) with exact counts, active work,
blockers and unverified layers. Do not modify the project or launch
duplicate builds merely to report status; do not activate execute/resume.
If no project is established, resolve context or ask one necessary question.

## Git identity preflight (CHG-005)

Before an authorized commit, inspect the local config, effective identity,
and trusted project history:

```sh
git config --local --get user.name
git config --local --get user.email
git var GIT_AUTHOR_IDENT
git var GIT_COMMITTER_IDENT
git log -5 --format='%h %an <%ae> | %cn <%ce>'
```

Missing local config is a diagnostic, not proof that the effective identity
is approved. Do not guess identity from a host account or environment.
Set verified owner-approved values only in the current repository if
authorized. Verify commit metadata with `git show -s --format=fuller HEAD`
before push. A published identity repair is a history rewrite: require
explicit approval, verify the actual remote head and use an exact
`--force-with-lease=<ref>:<expected-sha>` (never an unconditional force), preserve
unrelated history, and verify the result remotely. Never normalize
unrelated contributor identities or force-push by default.
