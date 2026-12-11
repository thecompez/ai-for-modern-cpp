# Executable system architecture reference slices

These are small, intentionally bounded reference systems, not deployable
production products. C++26 implements state transitions and transactional
persistence; CTest/CMake drives isolated temporary SQLite databases and
subprocesses, with a C++ query oracle. No production credentials or network
are used. Requires SQLite 3.24+ development headers/library when tests are ON.

## ADR-001 — Scope and architecture

Status: accepted for reference fixture; not a product architecture mandate.
Decision: separate producer and consumer state, local durable replicas, and a
trusted plugin boundary. Choose SQLite and subprocesses to exercise real
transaction and restart semantics without a broker or privileged infrastructure.
A purely in-memory simulation cannot prove those persistence properties; a
full production cluster would add setup cost and unrelated dependencies.
Acceptance: negative/positive behavior and real graph gates pass. Revisit if
adding a network protocol, concurrent relay, security boundary or real product.

## Distributed request and event processing

Producer and consumer own separate databases. The producer records the
business request and outbox row in one transaction. A repeated ID with the
same payload succeeds without duplication; a different payload is rejected.
A relay reads committed pending rows, delivers at least once, and acknowledges
only after consumer commit. Consumer inbox and effect commit atomically.
Process exit before commit proves SQLite rollback/recovery; exit after consumer
commit and repeated producer submission prove duplicate replay and unknown
outcome reconciliation at the process boundary. Repeated acknowledgement
is safe; unknown ID fails.

The test relay is intentionally single-message, manual and bounded. The
former scripting-language loopback adapter is no longer part of the fixture;
HTTP transport failure is not exercised. It does not claim a complete broker,
TLS/auth, concurrent relay leases, distributed transaction, retries with
jitter, or end-to-end exactly-once delivery. Production design must add
those applicable contracts, resource limits, schema versions, recovery and
observability. See ARC-015 and PRD-002/006.

## Local-first replication

Two durable SQLite replicas can edit independently. Each local edit persists
an operation and materialized state together. A Lamport counter and stable
replica identifier form an operation identity; exact replay is harmless,
conflicting identity payload is rejected. The explicit conflict policy for
this *single note* is last-writer-wins by (clock, replica), not wall time.
All committed operations can be replayed in any order. Tombstones prevent
stale resurrection; a newer intentional edit may restore a note.

Tests reopen processes/databases, exercise concurrent offline writes,
replay/reordering, conflict and deletion, and compare converged state.
Replica identities are persisted on first local edit. This assumes uniquely
provisioned trusted IDs; no authenticated network sync, change-log pruning,
multi-note domain invariant, peer discovery, encryption or migration is
implemented. LWW is not acceptable for arbitrary business invariants.
See ARC-013/016.

## Versioned plugin ABI

The C-compatible header exports one version-negotiating function and a
fixed-width API table. A separately built shared library provides opaque
state and explicit creator/processor/destroyer. The host resolves the symbol
through dlopen/dlsym or Windows LoadLibrary/GetProcAddress, validates
version, size and pointers, and destroys the instance before releasing the
library. Tests reject unsupported versions and invalid input, verify the
result, and repeat the load/use/unload lifecycle.

This is a trusted in-process plugin with no callbacks, asynchronous work,
cross-toolchain ABI guarantee or sandbox. The caller serializes access.
Untrusted plugins need process isolation. Windows branches are present but
not verified by Linux/macOS runs. See ARC-017.

## Run

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build -R 'system_reference_tests|plugin_reference_tests' --output-on-failure
```

Use a supported compiler and standard library. Passing these fixtures
establishes only the contracts exercised, not production readiness.
