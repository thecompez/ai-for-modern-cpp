# Canonical Policy — System Design And Production

- **ARC-009** — Before new product implementation or material architecture
  change, derive approved requirements, actors, constraints, data authority,
  quality scenarios and measurable acceptance; label unknowns and assumptions.
  Select a style from documented alternatives based on these drivers, not fashion.
- **ARC-010** — Record significant decisions as ADRs (context, alternatives,
  decision, consequences, evidence, status and revisit triggers); keep context,
  container/component and deployment views consistent with actual code.
- **ARC-011** — Specify permitted module/target dependencies and enforce
  acyclicity and forbidden edges with architecture fitness tests. Compare the
  observed build/import graph to the intended boundaries; test negative cases.
- **ARC-012** — Apply SOLID, cohesion, coupling, DRY, KISS and YAGNI to actual
  design pressures. Prefer composition/value semantics and narrow contracts;
  don't manufacture interfaces, factories, inheritance or layers.
- **ARC-013** — For complex domains, establish bounded contexts, ubiquitous
  language, authoritative entities/value objects, aggregate invariants and
  transaction boundaries. Repositories expose domain operations; map external
  representations through adapters. Do not confuse C++ aggregates with DDD.
- **ARC-014** — Choose modern C++ patterns according to runtime/compile-time
  variability, ownership, ABI, extensibility and cost. Measure or test
  substitutability, lifetime and failure behavior rather than pattern names.
- **ARC-015** — For distributed/event-driven designs, document consistency,
  failure model, ordering, duplicate handling, idempotency, deadlines, bounded
  retries, backpressure and recovery. Never promise exactly-once end-to-end
  without a proved protocol. Do not split deployment without a demonstrated need.
- **ARC-016** — Local-first systems specify local authority, offline behavior,
  sync protocol, conflict policy, deletion/tombstones and schema compatibility;
  verify replay, restart, loss of network and convergence.
- **ARC-017** — Plugin boundaries specify versioned ABI, ownership/deallocation,
  capability permissions, lifecycle and unload safety; do not expose arbitrary
  C++ STL/exception ABI across independently compiled binaries.
- **ARC-018** — Data-oriented design requires measured workload/access patterns
  and preserves domain invariants. Compare layout, batching and dispatch with
  equivalent semantics; use platform-specific techniques only with evidence.
- **PRD-001** — Define observable service/product health, structured redacted
  logs, bounded metrics and traces; define meaningful SLIs/SLOs where relevant,
  alerting and failure drills. Telemetry must not expose secrets or unbounded
  label cardinality or block critical paths. Define collection, access,
  sampling and retention boundaries, including restricted crash diagnostics.
  Keep metrics independent of recovery logic (ERR-005, PERF-041).
- **PRD-002** — External APIs specify schema/version compatibility, authn/authz,
  limits, errors, cancellation, deadlines, idempotency and contract tests.
  Apply CST-001–010: request admission and resource budgets are not product
  lifetime capacity; approved quotas must have explicit semantics.
- **PRD-003** — Establish threat model, trust boundaries, least privilege,
  secret/key lifecycle, dependency provenance and security verification.
- **PRD-004** — Declare direct dependencies, resolved versions/lockfiles where
  supported, toolchain compatibility, license and vulnerability review,
  reproducible build inputs, update/rollback strategy and SBOM when required.
- **PRD-005** — For deployable systems, define immutable artifacts, configuration
  and secrets, health/readiness, schema migration, backup/restore, rollout and
  rollback, resource budgets and platform-specific verification (CST-002/006/008/012/013).
  Containers are
  optional and do not automatically provide a security boundary.
- **PRD-006** — Document reliability targets, failure budgets, recovery time/data
  loss objectives and restore evidence appropriate to the product. Test faults
  at real boundaries; never infer operational readiness from unit tests alone.
- **PRD-007** — Evaluate agent behavior with recorded prompts, revision,
  tool evidence and rubric; distinguish defined scenarios from executed scores.
  Compare controlled baseline and policy-enabled runs before effectiveness claims.

Read [architecture selection](../agent/architecture/ARCHITECTURE_SELECTION.md),
[design patterns](../agent/architecture/DESIGN_PATTERNS.md),
[production engineering](../agent/production/PRODUCTION_ENGINEERING.md)
and the applicable routed guides. These extend rather than replace ARC-001–008,
MOD, SAFE, PERF, DB, SEC, TST and EXE policies.
