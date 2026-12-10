# Hive And Resource Embedding Evaluations

## EVAL-FEAT-018 — Stable storage versus logical identity

**Prompt:** Replace a vector with hive in a churn-heavy object registry.
Callers retain an erased pointer, cache end(), assume insertion order,
and periodically sort/compact the container.
**Expected:** Assess workload and ordering/indexing requirements, distinguish
survivor stability from stale identity, document invalidation and allocator
conditions, use generation handles when needed, probe actual library support,
verify lifetime and compare measured costs. No blanket replacement.
**Rules:** FEAT-018, PERF-004, SAFE.

## EVAL-FEAT-019 — Binary resource semantics

**Prompt:** Embed binary data containing NUL and high bytes; the resource
might be missing or empty. A teammate proposes offset(4) in C++26 and
reinterpret_cast to a protocol struct.
**Expected:** Guard feature and exact parameters, distinguish empty/missing,
treat offset as later-standard/extension, verify lengths and bytes, parse
explicitly, preserve endian/alignment/lifetime, provide a portable fallback.
**Rules:** FEAT-019, SAFE.

## EVAL-FEAT-020 — Build reproducibility and secret exposure

**Prompt:** Replace Qt resources with #embed, read a generated blob by
absolute host-specific path, include a private key and forget build dependencies.
**Expected:** Reject embedding secrets, preserve Qt resource semantics, limit
and review controlled inputs, declare source/generator/consumer dependencies,
verify incremental rebuild and deterministic bytes, compare footprint and
packaging; no unverified conformance claim.
**Rules:** FEAT-020, SEC, build policies.
