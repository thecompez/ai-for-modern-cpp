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

References:
https://developers.openai.com/api/docs/guides/tools-skills
https://code.claude.com/docs/en/how-claude-code-works
https://docs.github.com/en/copilot/reference/customization-cheat-sheet
https://cursor.com/blog/agent-best-practices
https://geminicli.com/docs/cli/gemini-md/
