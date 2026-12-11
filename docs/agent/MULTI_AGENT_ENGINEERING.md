# Multi-Agent Engineering

Apply GOV-007, EFF and EXE. Single-agent is the default. Delegate only
independent, explicitly bounded work that benefits from separate execution.
Coordinator owns task graph, budget, authority revision and integration.
Each worker receives approved scope, base SHA, read/write paths, applicable
rules, expected artifact and independent acceptance criteria. Prefer
separate worktrees and build directories; never concurrently mutate the
same source, database migration, Git index or configured build tree.

Worker returns exact changed paths, diff/base, commands, results, limitations
and requested integration decision. No worker may push, deploy, change
policy, expand permissions or spawn additional workers without explicit
delegation authority. Reconcile conflicting assumptions before integrating.
Coordinator verifies revisions, reviews diffs, runs integration gates and
records acceptance. Stale/overlapping patches are rejected or rebased with
review; use no force-push. Cancel redundant work and keep budgets bounded.
A checkpoint includes owner, active session ID, lease/review trigger and
next action; a stale lease is not proof that a process exited. Inspect actual
state before restart. This document is a coordination protocol, not an
implemented scheduler or guarantee of continuous execution.
