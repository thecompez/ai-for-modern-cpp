# Agentic Engineering Framework — Delivery Roadmap

The framework extends the existing knowledge repository, not an autonomous
model runtime. Each status below distinguishes implementation from acceptance.

| Phase | Deliverable | Evidence / remaining scope |
|---|---|---|
| P00 | Synchronize main; integrate optional Pre-Safety | Standalone compiler fixtures; production target/platform qualification separate |
| P01 | Governance / trust / exceptions | Canonical GOV, review/evals; host enforcement not supplied by Markdown |
| P02 | Registry / context | Native policy module derives rule blocks and routes; semantic applicability still reviewed |
| P03 | Selective policy and profiles | CLI selection + three skills; consumer code not automatically changed |
| P04 | Native aimcpp CLI | Local read-only registry, doctor, select, context, audit plan and diff |
| P05 | Specs, records and handoffs | JSON schemas + CMake structure/hash checks; independent acceptance required |
| P06 | Paired agent evaluation | Offline collector, independently pinned manifest, complete paired preflight, opaque identifiers and critical-failure-aware scoring; real model trials NOT VERIFIED |
| P07 | Multi-agent coordination | Ownership/handoff protocol; actual parallel client integration NOT VERIFIED |
| P08 | Distribution and migration | Exact Git revision/clean authority checks, lock and selection diff tested with isolated Git history; no automatic network fetch or consumer mutation |
| P09 | Advanced C++ | Runtime reference and feature probes; unsupported and platform-specific features explicitly NOT VERIFIED |
| P10 | Agent adapters and CI | Structural adapter regression gate; hosted CI 48845722947 passed 9/9 at 0b0159f; actual client discovery/behavior NOT VERIFIED |

Next acceptance gates: run hosted jobs for the updated adapter/evaluation
mechanisms, independently execute paired model trials, and apply the
migration protocol to one owner-approved consumer before expanding rollout.
The canonical policy remains under docs/policy. Do not count structural
coverage as full behavioral verification.
