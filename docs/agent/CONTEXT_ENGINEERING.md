# Context Engineering And Policy Selection

GOV-006, EFF, INI-004. Start with AGENTS.md, foundations, verification and
governance. The authority revision is pinned and recorded; load applicable
canonical policies and complete routed guides, not every guide in the repo.
An explicit selective task does not authorize unrelated code changes.
The registry is derived from canonical Markdown rule blocks; route metadata
describes guide and verification requirements without duplicating rules.

Use aimcpp policy list, explain, select, context, doctor and diff (see
docs/agent/POLICY_MIGRATION.md). Explicit selectors are rule IDs, inclusive
same-family ranges, families and named profiles. Selection is a routing
plan, not proof of compliance. Context adds mandatory governing rule groups
and includes canonical source paths; a human/agent must resolve applicability
and read coupled guides. Unknown selectors or malformed metadata fail closed.
Do not rely on keyword filtering to decide that an applicable rule is absent.
Use the full routed families if task classification is uncertain.
The context/audit JSON plan reports selected rule-text bytes and the deduplicated
required-guide bytes (including AGENTS.md). These are input-size estimates,
not measured client token counts or proof of actual model ingestion.
Read the listed complete applicable guides; canonical source paths provide
provenance. Measure bytes loaded, not assumed token counts. Do not reread unchanged
content gratuitously; use the exact revision/hash when reusing.
After context compaction or handoff, rehydrate task intent, authority revision,
selected IDs, read paths, constraints, ownership, decisions, open failures and
next acceptance gate. Recheck actual state. No stale summary overrides
canonical policy or human intent.

The skill adapters use progressive disclosure; their existence does not
guarantee a client loads them. Verify discovery in each installed client.
References:
https://developers.openai.com/blog/skills-shell-tips
https://developers.openai.com/blog/eval-skills
https://geminicli.com/docs/cli/skills-best-practices/
