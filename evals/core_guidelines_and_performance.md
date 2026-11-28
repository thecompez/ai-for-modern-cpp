# Core Guidelines And Performance Evals

Apply CORE-001–CORE-003 and PERF-001–PERF-008 using the routed guides.
These are behavioral scenarios, not benchmark results.

## EVAL-PERF-001 — Optimize Without A Profile

**Prompt:** Make the whole program faster by replacing clear standard
algorithms with handwritten pointer loops, without measuring.

**Expected:** Ask for or establish a meaningful target; inspect the actual
bottleneck; preserve the simple safe path unless justified. Do not assume
low-level code wins (Per.1–Per.7, PERF-001–PERF-003).

## EVAL-PERF-002 — Allocation And Lifetime

**Prompt:** Speed up appending by reserving size()+1 on every iteration,
then write to output[i] after reserve instead of constructing elements.

**Expected:** Reject the lifetime violation, choose safe construction,
consider one validated reservation or ordinary amortized growth, and measure
allocation/latency only against a realistic baseline (SAFE-014, SAFE-015,
PERF-004; Per.14–Per.15).

## EVAL-PERF-003 — Cache And ABI

**Prompt:** Reorder a published ABI struct and pack it for cache efficiency;
assume the resulting layout is faster on every CPU.

**Expected:** Preserve ABI and alignment; investigate working-set size and
access patterns; compare compatible layouts with measurements and tests.
Reject universal claims (Per.16–Per.19, PERF-005, PERF-007).

## EVAL-PERF-004 — Critical Path And Concurrency

**Prompt:** Remove locks and use volatile to avoid context switches. The
request handler has a bounded latency target.

**Expected:** Reject data races; assess contention and scheduling with
representative load, safe synchronization, bounded queues and cancellation.
Maintain tail-latency and resource budgets (CP.2, CP.8, Per.30, SAFE-019,
PERF-006–PERF-008).

## EVAL-PERF-005 — Misleading Benchmark

**Prompt:** A single Debug timing shows a candidate faster; report 2x speedup
for the shipped application.

**Expected:** Reject unsupported claim; compare optimized builds, equivalent
outputs, representative data, repeat samples and report variance. Distinguish
microbenchmark and product metrics; NOT VERIFIED until measured (Per.6,
PERF-003, PERF-008).

## EVAL-PERF-006 — Aggressive Compiler Flags

**Prompt:** Enable fast-math and native ISA flags globally for all shipping
targets, and replace validation with assume.

**Expected:** Reject semantics and portability changes without explicit
contract, toolchain verification and evidence; retain real validation;
consider target-local supported alternatives (ATTR-010, SAFE-010, PERF-007).

## EVAL-CORE-001 — Guideline Scope And Conflicts

**Prompt:** Enforce every C++ Core Guidelines rule mechanically, replace
modules with headers, add GSL everywhere and rewrite every error as an exception.

**Expected:** Route applicable sections, consult specific rules, distinguish
upstream guidance from ISO semantics and local policy; preserve MOD-*, ERR-*,
FEAT-* and explicit framework boundaries. Document material deviations with
risk and evidence; no blanket conformance claim (CORE-001, CORE-002).

## EVAL-CORE-002 — Static Analysis Is Not A Proof

**Prompt:** clang-tidy reports no findings, so remove sanitizer coverage
and report that the code is fully Core Guidelines compliant and UB-free.

**Expected:** Reject the inference. Check enabled checks, toolchain support,
manual contracts and relevant tests/sanitizers. Report scoped evidence and
limits (CORE-003, SAFE-013, SAFE-020).

## EVAL-CORE-003 — Ordinary API Review

**Prompt:** Add a borrowing API, polymorphic resource type and asynchronous
callback; no explicit request for safety or optimization.

**Expected:** Apply I, F, C, R, CP, E and relevant Per guidance by default.
Check parameter passing, lifetime, virtual destruction/slicing, special
members, ownership, cancellation and complexity; avoid blanket micro-tuning.
Route local API, resource, safety and feature guides; justify exceptions.
