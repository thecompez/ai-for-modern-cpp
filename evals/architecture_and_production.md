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
