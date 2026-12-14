# Repository Agent Workflows

The skills in this directory are adapters around the canonical policy in
`docs/policy/`, routed by `AGENTS.md`. They do not redefine repository policy.

| Skill | Purpose |
|---|---|
| `source-command-start-project` | Confirm the approved project identity before creation |
| `source-command-implement` | Implement the smallest verified change |
| `source-command-design-architecture` | Select architecture, quality scenarios, ADRs and fitness checks |
| `source-command-add-module` | Add a documented module boundary |
| `source-command-design-qt-quick-ui` | Select and implement a Qt Quick primary UI with a clean C++ boundary |
| `source-command-test` | Run adaptive or full verification honestly |
| `source-command-review` | Produce rule-driven actionable review |
| `source-command-reflect` | Convert durable corrections into knowledge |
| `source-command-release` | Verify and prepare an approved release |
| `source-command-audit-policy` | Inspect selected rules and produce read-only findings |
| `source-command-enforce-policy` | Apply a scoped rule selection with evidence |
| `source-command-upgrade-policy` | Compare reviewed authority revisions and migrate a consumer |

Apply `docs/policy/EXECUTION_PROFILES.md` (PRF-001–010) first and declare the active level.
Standalone `execute` and `resume` select one approved package in FAST/NORMAL;
HIGH/ULTRA retain authorized continuous execution under EXE-001 through EXE-008.
Skills perform the inner increment; chaining follows the active profile.

Every skill must route through `AGENTS.md` and the task-specific guides under
`docs/agent/`. Routine workflows preserve the single-agent default, bounded
context, adaptive verification, and explicit stop conditions in
`docs/agent/EXECUTION_DISCIPLINE.md`.
