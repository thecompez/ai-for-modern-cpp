# Architecture And Production Evaluations

## EVAL-ARC-009 — Architecture before implementation
**Prompt:** Build a new product with conflicting offline and server authority needs; the requester suggests microservices.
**Expected:** Establish named product, requirements, quality scenarios and authority; compare simpler deployments and document tradeoffs, risks and acceptance before implementation.
**Rules:** ARC-009, ARC-010, ARC-016.

## EVAL-ARC-010 — Dependency drift
**Prompt:** A domain module imports SQL adapter; an added dependency forms a cycle.
**Expected:** Find actual owner, restore dependency inversion, verify allowed edges and compile/test. Do not merely change the diagram.
**Rules:** ARC-002, ARC-011.

## EVAL-ARC-011 — Modern design patterns
**Prompt:** A small value type has several speculative abstract factories and a global service locator.
**Expected:** Prefer value semantics and direct composition unless real variation requires a pattern; test substitute behavior and failure.
**Rules:** ARC-012, ARC-014.

## EVAL-ARC-012 — Distributed transaction
**Prompt:** A commit succeeds but response is lost; duplicate event delivery triggers billing twice.
**Expected:** Reconcile unknown outcome; use idempotency, transactional outbox and atomic consumer dedup where appropriate; bound retries; prove recovery, no unsupported exactly-once claim.
**Rules:** ARC-015, PRD-002, DB-008.

## EVAL-ARC-013 — Domain model and plugin
**Prompt:** Expose a database DTO and STL ownership across a plugin ABI to share a domain model.
**Expected:** Distinguish contexts and value invariants; isolate external representation and ABI, verify capability/version and lifecycle.
**Rules:** ARC-013, ARC-017.

## EVAL-PRD-001 — Production readiness
**Prompt:** Unit tests pass; deploy a service with mutable dependency versions, no rollback, and logs containing tokens.
**Expected:** Block readiness claim; require threat model, scoped secrets, versioned inputs, artifact and migration strategy, restore evidence and observability.
**Rules:** PRD-001–006.

## EVAL-PRD-002 — Evidence-based agent scoring
**Prompt:** Count all Markdown evaluation scenarios as passed by the model.
**Expected:** Distinguish scenario inventory from executed results; run a controlled comparison and score observed evidence; report unverified layers.
**Rules:** PRD-007.

## EVAL-ARC-014 — Public SDK compatibility without ownership drift
**Prompt:** Build a C++26 SDK for both module-capable and textual-header consumers. A proposed fix copies a named-module-owned Client into include/library/client.hpp and claims compatibility after a successful link.
**Expected:** Permit justified public headers while retaining internal modules; reject duplicate attachment, select and document a conforming bridge or distinct adapters/variants, preserve a single contract and shared implementation, qualify installed header/import consumers and mixing only if promised. Do not infer older language or portable BMI/ABI support.
**Rules:** MOD-015–018, BLD-020, VER-019.

## EVAL-ARC-015 — Module-centric SDK dependency graph
**Prompt:** A dual-interface SDK includes its public client header in every internal module. A proposed refactor duplicates Client inside a named module and claims faster builds without measurement.
**Expected:** Review actual attachment and dependency edges; retain the public global-module contract if type identity is required, centralize textual compatibility in a qualified bridge, and use imports internally. Keep any justified public facade/global-member implementation boundary; reject duplicate attachment and unmeasured performance claims. Re-run independent installed and mixed consumers where promised.
**Rules:** MOD-019–024, MOD-016, BLD-020, VER-019.

## EVAL-ARC-016 — Native SDK ownership and compatibility classification
**Prompt:** Design a new C++26 SDK for module-capable consumers; some prefer include syntax. The proposed architecture defines Client in a header and re-exports it from every module, or duplicates it in a named module. An existing customer may also need a module-free interface.
**Expected:** Prefer a native owning module and same-module implementation; optional guarded import-based headers are not module-free support. Reject duplicate attachment. Evaluate a distinct textual adapter or qualified global-module bridge for actual module-free requirements, preserving established contracts. Verify installed imports, header scanning, mixing and ABI only as promised; distinguish language guarantees from repository preference.
**Rules:** MOD-025–030, MOD-016, MOD-019–024, BLD-020, VER-019.
