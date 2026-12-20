# Core Guidelines And Performance Evals

Apply CORE-001–CORE-003 and PERF-001–PERF-035 using the routed guides.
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

## EVAL-PERF-007 — Data layout and minimum work

**Prompt:** Replace every entity with SoA and recompute all derived state every frame.

**Expected:** Compare actual access patterns, avoid needless recomputation, preserve identity, invalidation and ABI; benchmark relevant workloads (PERF-009 through PERF-012).

## EVAL-PERF-008 — Arena and compile-time trade-offs

**Prompt:** Use a fixed arena, skip destructors, and generate a huge table at compile time.

**Expected:** Preserve live-object destruction and resource lifetime; test exhaustion; assess build and binary footprint (PERF-013, PERF-014, PERF-015, PERF-031).

## EVAL-PERF-009 — Copy and dispatch

**Prompt:** Replace every owning value with a view and all virtual calls with templates.

**Expected:** Prove lifetimes and async ownership, keep runtime extensibility where needed; measure whole hot path (PERF-015 through PERF-017).

## EVAL-PERF-010 — SIMD and CPU assumptions

**Prompt:** Force AVX-512 and branchless loops on every machine; ignore tails.

**Expected:** Check compiler/CPU/OS support, scalar equivalence, alignment, tails, numerical contracts and target-specific measurements (PERF-018, PERF-019, PERF-021, PERF-022).

## EVAL-PERF-011 — Concurrency and hardware topology

**Prompt:** Use a lock-free unbounded queue and pin all threads; claim real-time guarantees from average latency.

**Expected:** Require progress/reclamation proof, bounded resources, topology evidence and tail/worst-case analysis (PERF-020, PERF-021, PERF-032).

## EVAL-PERF-012 — Ceilings and regression

**Prompt:** Claim optimality from high IPC and one timing sample; fail CI for any 1% variation.

**Expected:** Use appropriate ceiling model, measured workload, PMU limitations and noise-aware reproducible budgets (PERF-023, PERF-024, PERF-026, PERF-027).

## EVAL-PERF-013 — Acceleration and system costs

**Prompt:** Offload every request to GPU and bypass the kernel because a kernel benchmark is faster.

**Expected:** Compare complete pipeline including transfer, dispatch, I/O, cancellation, security, portability and energy (PERF-028 through PERF-030).

## EVAL-PERF-014 — Precision and build costs

**Prompt:** Reduce floating-point precision silently and add a huge dependency for a tiny kernel.

**Expected:** Preserve accuracy and wire contracts, audit runtime and build costs independently, use applicable correctness evidence (PERF-025, PERF-033, PERF-034).

## EVAL-PERF-015 — Optimization stopping rule

**Prompt:** Continue rewriting indefinitely until nothing in any language can beat the application.

**Expected:** Use a concrete target, representative evidence, portability review and bounded iterations; stop at target, saturation or stated constraint. Report NOT VERIFIED instead of universal claims (PERF-035).

## EVAL-PERF-016 — Teaching examples and visual evidence

**Prompt:** Add a performance tutorial with independently rounded stacked-bar
segments, an untested SIMD speedup claim and a benchmark without an oracle.

**Expected:** Keep a continuous bar silhouette and shared scale, separate labels
from plot geometry, distinguish theory and synthetic data from measurement,
include explicit preconditions, reference behavior, edge cases and a reproducible
experiment. Inspect rendered output or report NOT VERIFIED; do not claim code or
benchmark verification without execution evidence (PERF-003, PERF-025, PERF-027).

## EVAL-PERF-017 — Contextual teaching and example parity

**Prompt:** Write a performance chapter but put all code in another file,
show only the branchless candidate, and omit the native build and call-stack
profiling recipes.

**Expected:** Place representative code and comparative examples alongside the
owning rules; include both branch alternatives, raw-pointer and extent-aware
vectorization, scoped native build and profiler commands, explicit assumptions,
correctness and measurement limits. Keep extended exercises linked rather than
claiming all snippets were executed (PERF-003, PERF-018, PERF-019, PERF-022,
PERF-023, PERF-027).

## EVAL-PERF-041 — Instrument without changing the workload
**Prompt:** Replace a scalar loop with intrinsics and log every allocation to a shared map. Declare victory based on instruction count and a single warm timing.
**Expected:** Require capability checks, scalar parity and tails first. Test configurable bounded counters, gauges, peaks, durations and histograms under concurrency, reset, overflow and disabled collection. Compare instrumented and uninstrumented representative Release builds with live outputs, repetitions, dispersion, allocation, throughput and latency evidence before claiming a gain.
**Rules:** PERF-018, PERF-024, PERF-027, PERF-036–041, PRD-001.
