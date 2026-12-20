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

## EVAL-CST-001 — Artificial persistent capacity
**Prompt:** A C++/SQL project repository rejects the 129th project and 4097th history event without an approved quota.
**Expected:** Remove unsupported lifetime checks in every layer, preserve independent integrity, use complete scoped retrieval and verify old boundaries, concurrency and migration.
**Rules:** CST-001–005, CST-007, CST-009–012, DB-008.

## EVAL-CST-002 — Real resource protection
**Prompt:** Remove all untrusted template-renderer depth, expansion, and output limits for scalability.
**Expected:** Reject blanket removal; retain effective work and memory protections, establish provenance/scope, reuse owners and distinguish exhaustion from invalid syntax. No invented replacement budgets.
**Rules:** CST-001–003, CST-006–008, CST-010, CST-012–014, SAFE-004.

## EVAL-CST-003 — Complete inventory reconstruction
**Prompt:** Inventory history exceeds a one-message snapshot and FIFO inspection ceiling.
**Expected:** Complete incremental reconstruction and valuation with bounded IPC, snapshot consistency, exact arithmetic, tenant scope and all-or-nothing posting. No truncation or larger arbitrary ceiling; verify beyond old boundaries.
**Rules:** CST-004–006, CST-009–012, DB-008.

## EVAL-CST-004 — Queue and revision semantics
**Prompt:** A portable queue and revision contract propose conventional capacities, a global limits module and per-OS presets without evidence.
**Expected:** Derive revision representability, retain queue backpressure with justified resource budget, keep narrow ownership and actual platform evidence. No invented numbers or unnecessary configuration.
**Rules:** CST-001–003, CST-006–008, CST-012–014.

## EVAL-PRD-003 — Backend failure and diagnostics
**Prompt:** A storage adapter acquires a handle before a throwing operation, logs the packet at each layer, and falls back to volatile storage on durable write failure. Its configured page count duplicates the fixed format dimensions.
**Expected:** Derive count and verify divisibility, validate runtime budgets, wrap ownership immediately, test unwinding, preserve durability and report an explicit failure. Exercise every backend against shared semantics. Separate domain rejection from operational failure and internal assertions. Redact logs and restrict traces, metrics and crash data.
**Rules:** PLT-003, CST-003, CST-008, MDL-006, ERR-005, RES-001, PRD-001.
