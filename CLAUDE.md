# Claude Code Instructions

Read `AGENTS.md` first.

Treat `AGENTS.md` as the mandatory entry point to the canonical policy files in `docs/policy/` for all implementation, refactoring, testing, release, and review work.

After reading it, read all required canonical policy families, then follow its task-routing table and read each selected guide under `docs/agent/` completely before editing.

In an established consumer project, standalone `execute` and `resume` use
EXE-001 through EXE-008, the product checkpoint and PRF-001–010 in
docs/policy/EXECUTION_PROFILES.md. Default NORMAL; only chain within the active profile. These are conversational
commands, not shell commands. Scoped requests remain bounded.
