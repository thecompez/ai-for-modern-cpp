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

## Conversational and MCP clients

For read-only status and progress polling, request the smallest supported
structured view. Keep the exact state, revision or checkpoint identity,
phase/step, session ID, exit status and evidence references. If a tool has
no compact view, a client-side projection may be used only after validating
its structured response. Do not replace the original evidence. Expand the
full status, relevant source and causal diagnostics before planning, repair,
resume after failure or acceptance review. Missing evidence is not success.

When a conversational session already holds complete applicable guidance,
reuse it by pinned revision and path; on revision drift, uncertainty or
context loss, rehydrate the required content. Do not use an abbreviated
policy pack as a substitute for mandatory complete applicable rules.
Batch independent reads when supported, return only task-relevant fields,
and avoid reloading the same unchanged context. Record observed response
bytes, elapsed time, tool calls and acceptance separately; report actual
model tokens or subscription usage only when the client exposes them.

The skill adapters use progressive disclosure; their existence does not
guarantee a client loads them. Verify discovery in each installed client.
References:
https://developers.openai.com/blog/skills-shell-tips
https://developers.openai.com/blog/eval-skills
https://geminicli.com/docs/cli/skills-best-practices/
