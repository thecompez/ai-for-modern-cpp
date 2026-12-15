# Agent Compatibility And Adapter Verification

Canonical AGENTS.md and policy files are the single source of truth.
Keep platform adapters short; they route rather than clone rules. Inspect
actual installed client versions, instruction discovery and precedence,
scope inheritance and authorization before claiming compatibility.
Codex and compatible agents use .agents/skills; Claude Code uses CLAUDE.md
and existing commands; Copilot uses .github/copilot-instructions.md and
supported skills; Cursor uses .cursor/rules; Gemini uses GEMINI.md.
No adapter grants permissions. Do not install executable hooks by default.
A hook must be opt-in, deterministic, scoped and host-reviewed; it cannot
replace branch protections or trusted CI. Read-only review agents must
not be given write credentials. Verify discovery, one bounded task and
one negative authority case per client/version. Until actual runs, adapter
compatibility is structural only, NOT VERIFIED for agent behavior.

For opt-in cross-session supervision, apply ORC and the
[OpenAI Dot adapter](orchestration/OPENAI_DOT.md) when that host is selected.
Verify actual task inspection, scheduling, delegation, and stop controls;
a prompt or adapter document is not proof of host execution.

## Structural regression gate

Run `cmake -P scripts/check-agent-adapters.cmake` from the knowledge checkout.
The gate validates the repository-specific Skill front matter subset, names,
canonical entrypoint routing, one-to-one Claude command coverage and inventory.
CTest exercises invalid names, missing and orphan commands. This is not a
general YAML parser, installed-client discovery test, or semantic authority
test. Client-specific positive and negative trials remain required.

References:
https://developers.openai.com/api/docs/guides/tools-skills
https://code.claude.com/docs/en/how-claude-code-works
https://docs.github.com/en/copilot/reference/customization-cheat-sheet
https://cursor.com/blog/agent-best-practices
https://geminicli.com/docs/cli/gemini-md/
