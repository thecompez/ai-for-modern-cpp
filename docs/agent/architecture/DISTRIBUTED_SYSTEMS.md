# Distributed, Event-Driven, Local-First And Plugin Systems

ARC-015–018. Distribution is a deployment choice, not a synonym for modules.
Start with explicit failure/consistency model, authority, topology and trust
boundaries. Document expected behavior under partition, process crash,
duplicate/reordered messages, slow dependency and incompatible version.

- Set end-to-end deadlines, cancellation and bounded queues. Retry only
  classified transient errors with bounded exponential backoff/jitter within
  budget; unknown outcomes require reconciliation or idempotency. Use circuit
  breakers/bulkheads when isolation helps; test recovery and overload.
- Events have stable IDs, schema versions and documented ordering scope.
  At-least-once delivery requires durable deduplication or idempotent handling.
  Transactional outbox writes event and business change atomically; relay may
  duplicate, consumer inbox/dedup must share its business transaction.
  Saga compensation is a business action, not automatic rollback.
  CQRS separates read/write models when justified; event sourcing is distinct
  and requires replay, versioning, snapshot/recovery and privacy strategy.
- For offline-first flows define local commit, sync checkpoints, conflict
  resolution per field/invariant, tombstones, causal/version metadata, restart
  and convergence. CRDTs only for compatible semantics; not every invariant
  can be merged automatically. Test offline edits, concurrent replicas,
  retries, deletion and migration. Don't silently drop conflicts.
- Plugins: versioned boundary, feature negotiation, explicit allocator/
  deallocator, error translation, ownership and callback/thread shutdown.
  Prefer stable C ABI or verified homogeneous ABI when applicable. Untrusted
  plugins require process isolation/permissions; unloading requires no live
  objects, code pointers, tasks or callbacks. Test version mismatch.
- Data-oriented systems: profile actual traversal and memory traffic;
  compare AoS/SoA, contiguous data, batches, SIMD and cache behavior; keep
  domain invariants, bounds and lifetime. Do not assume SoA always wins.

Test faults deterministically and against actual transports/storage where
appropriate. Document operational cost and failure modes, not just diagrams.
See PERF, DB, FEAT and production policies. The [executable system reference slices](../../../tests/fixtures/system_reference/README.md) demonstrate real SQLite transactions, process crash/restart, loopback lost responses, offline convergence and dynamic plugin loading. Their stated limits remain binding.
