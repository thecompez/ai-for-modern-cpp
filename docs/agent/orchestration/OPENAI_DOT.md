# OpenAI Dot — Persistent Engineering Adapter

Apply [ORC](../../policy/PERSISTENT_ORCHESTRATION.md) and
[the orchestration guide](../PERSISTENT_ORCHESTRATION.md).
This is a host adapter, not an implemented Dot integration or a guarantee of
continuous processing. Dot can delegate tasks to Codex and arrange recurring
checks when supported; delegated work uses applicable usage allowances.
A delegated task does not automatically inherit all Dot conversations.

Official references:
- https://help.openai.com/en/articles/20001530-getting-started-with-your-dot
- https://developers.openai.com/training/walkthroughs/dots/work-and-codex

## Setup

1. Open your Dot in ChatGPT. Connect the selected project and choose its
   actual Codex environment (cloud or an available authorized local computer).
   Confirm repository access, branch, compiler/dependencies and test access.
2. Approve one mission, HIGH or ULTRA, its release/roadmap scope, delivery
   permissions and resource budget. Pin the engineering authority revision.
   Reuse the product's existing roadmap, protocol and checkpoint.
3. Ask Dot to verify task creation, status/result inspection, and supported
   recurring supervision. Record actual task/schedule identifiers if exposed.
   If unavailable, use explicit resume instead of claiming automatic execution.
4. Run a bounded trial before continuous mutation: inspect one package,
   complete it, reconcile its evidence, and recover in a second session.
   Test duplicate prevention and pause/cancel without destructive changes.
5. Approve activation for the intended mission and inspect the actual
   schedule/task state in the host. Use a single supervisor per mission.

## Starter prompt — existing project

```text
Execution Level: HIGH

Project: [exact project name and repository URL]
Environment: [existing Codex cloud or authorized local environment]
Mission: [approved release or roadmap scope]
Budget: [approved usage/time/cadence limits]
Delivery: [local changes or PR; separately authorized merge/push if any]

Adopt https://github.com/thecompez/ai-for-modern-cpp.
Resolve the proposed authority commit, obtain approval if an upgrade is
needed, and pin the exact approved revision. Read AGENTS.md, the applicable
canonical policies, ORC and the OpenAI Dot adapter.

Act as the persistent engineering supervisor of this approved mission.
Reuse and reconcile the canonical roadmap, execution protocol and checkpoint.
Verify actual environment, task delegation, result inspection, supported
recurring supervision and pause controls. Report unavailable capabilities.
Do not create redundant trackers, scripts or duplicate active tasks.

Delegate one dependency-ready coherent package to Codex with a self-contained
handoff. Reconcile actual results and acceptance evidence; continue the next
authorized package when no eligible worker is active. Use supported completion
events or an explicitly authorized recurring check; record actual trigger/task
references. Do not wait for manual resume when supported and authorized.

Honor PRF/GOV/EXE/ORC, usage limits, existing ownership, and delivery permissions.
Stop dispatch on pause or mission closure. Never claim background execution
that was not actually configured or acceptance that was not verified.
Do not deploy, force-push, expand scope or incur extra costs without approval.

Begin with repository and host reconciliation and one bounded acceptance trial.
```

For a new product use START_PROJECT and the project-name/approved-scope gate
before implementation. Once approved, use the same ORC setup.

## Operational commands (natural language, not built-in Dot commands)

- Status: "Inspect the actual active Codex task, accepted packages, blockers,
  next action, and supervision state for [mission]. Read-only."
- Resume: "Recover [mission] from the canonical checkpoint and actual host
  state; dispatch only if no eligible owner is active and authorization holds."
- Pause: "Pause persistent execution for [mission], disable future execution
  triggers, and safely hand off or cancel active work when supported."
- Close: "Reconcile release acceptance for [mission]; stop execution triggers
  only when accepted or explicitly cancelled. Report remaining work."

## Acceptance

Record actual observed host capabilities and references. Verify that a second
session receives its own complete handoff, an active task is not duplicated,
and pause prevents new dispatch. Report unavailable scheduling, status or
local access rather than promising uninterrupted execution. This repository
does not claim a live Dot trial has been performed.
