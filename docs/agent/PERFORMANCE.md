# Performance Engineering

Canonical rules: PERF-001–PERF-008 in [AGENTS.md](../../AGENTS.md).
Upstream: [C++ Core Guidelines — Performance](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines?#s-performance).
See [CORE_GUIDELINES.md](CORE_GUIDELINES.md) for other rule families.

## Default Engineering Review

All C++ changes consider time/space complexity, likely input size, allocation,
copying, data access, I/O and synchronization as relevant. Prefer the
simplest correct efficient implementation; do not profile every trivial
change. Explicit performance requirements, a measured regression or changes
to a known critical path trigger the full evidence workflow. If a requirement
is not quantified, state the proposed metric and assumptions rather than
inventing a budget. Safety, invariants and portability are constraints.

## Upstream Performance Rule Coverage

| Rule | Operational interpretation |
|---|---|
| Per.1 | Require a reason for optimization work. |
| Per.2 | Preserve clarity until a concrete need justifies complexity. |
| Per.3 | Measure system bottlenecks rather than tuning irrelevant code. |
| Per.4 | Compare simple and elaborate implementations; complexity is not evidence. |
| Per.5 | Prefer useful abstractions; lower-level code is not inherently quicker. |
| Per.6 | Require reproducible measurement for performance claims. |
| Per.7 | Retain type, extent and other useful information in interfaces. |
| Per.10 | Exploit static typing where it preserves clear semantics. |
| Per.11 | Use compile-time computation when appropriate; assess build and binary cost. |
| Per.12 | Remove unnecessary aliases where ownership and semantics permit. |
| Per.13 | Remove unnecessary indirection without breaking stable interfaces. |
| Per.14 | Avoid repeated avoidable allocation and release. |
| Per.15 | Respect allocation-free requirements on latency-critical branches. |
| Per.16 | Evaluate compact representations and working-set size. |
| Per.17 | Consider hot-member layout only with evidence and ABI review. |
| Per.18 | Account for footprint, cache misses and bandwidth. |
| Per.19 | Prefer predictable locality when the data representation and algorithm permit. |
| Per.30 | Reduce avoidable scheduling/context-switch overhead on critical paths. |

Several upstream entries have incomplete rationale/enforcement; the local
interpretations are scoped engineering guidance, not blanket requirements.

## Evidence Workflow

1. Define workload, metric, baseline revision and target (throughput, median
   and tail latency, memory peak, allocation count, CPU time, frame time,
   energy or build cost as relevant). Select realistic data sizes,
   distributions, concurrency, cache state and error paths.
2. Profile the actual bottleneck with an appropriate tool: e.g. Linux perf,
   Instruments, ETW/WPA, Qt Creator QML Profiler, allocation profiling or
   end-to-end tracing. Separate CPU, memory, I/O, GPU and scheduler limits.
3. Compare algorithmic alternatives first. Inspect optimized code or compiler
   vectorization reports only if relevant to the measured bottleneck.
4. Make the smallest justified change. Preserve API, ABI, numerical
   behavior, error handling, lifetime and synchronization guarantees.
5. Benchmark baseline and candidate in equivalent optimized builds
   (normally Release or RelWithDebInfo with recorded flags). Record revision,
   compiler/STL, flags, hardware/OS, workload, commands, warmup, sample count,
   distribution and variability. Separate setup from the timed path unless
   setup is part of the workload; prevent dead-code elimination using the
   benchmark harness and verify equivalent results. Account for frequency,
   thermal conditions and background load; distinguish cold/warm runs.
6. Run applicable behavior, boundary, failure and sanitizer tests separately.
   Compare meaningful metrics and trade-offs, including regressions on other
   relevant workloads/targets. Report raw results or paths and uncertainty.
   Without valid measurements, performance improvement is NOT VERIFIED.
7. Keep a reproducible benchmark or trace recipe when practical. Use suitable
   dedicated runners, tolerances and baseline comparisons for performance
   gates. Ordinary unit tests should not rely on unstable wall-clock timings.

## Cost Model And Decision Checklist

- **Algorithms:** select data structures by operations and workload; avoid
  accidental quadratic scans, redundant sorting, repeated parsing and
  recomputation. Big-O is not a prediction of absolute latency.
- **Copies and ownership:** use value semantics for cheap values; borrow
  only with a lifetime proof; move at actual ownership transfers. Prefer
  return-value optimization over gratuitous std::move on local returns.
  Account for shared ownership/ref-count traffic and Qt detach costs.
- **Allocation:** when the final count is known and validated, reserve once
  for append operations; reserve never creates live elements (SAFE-014).
  Avoid reserve(size + 1) on every append. Evaluate allocation count and
  working set before adopting custom allocators, arenas or std::pmr;
  preserve allocator and resource lifetimes.
- **Locality:** prefer appropriate contiguous storage and traversal order.
  Evaluate cache misses, bandwidth, layout/padding, hot/cold separation and
  false sharing only where relevant. AoS vs SoA, prefetching and alignment
  need workload evidence; never violate aliasing or change public layout
  silently.
- **Concurrency and I/O:** batch when semantics permit, bound queues and
  concurrency, account for backpressure and cancellation, avoid unnecessary
  wakeups, locks and context switches. Never use volatile as synchronization.
  Use lock-free designs only with a proven correctness/progress and lifetime
  strategy plus evidence; preserve GUI-thread responsiveness.
- **Compiler and CPU:** use meaningful concepts and constexpr when
  appropriate. SIMD, execution policies, LTO, PGO, branch hints and target ISA
  flags require supported compiler/library/CPU paths, correctness checks and
  measured gains; do not assume compiler-specific effects. Fast-math flags
  can change floating-point semantics; don't enable them silently.
- **System:** optimize the actual bottleneck, including network round trips,
  storage, serialization, rendering/upload and event-loop work where relevant.
  A faster isolated routine may not improve the end-to-end product.

## Reporting

Record baseline/candidate revisions, commands, configuration, workload,
sample count and measured results (with units and dispersion), correctness
tests, costs/trade-offs and remaining NOT VERIFIED surfaces. Report whether
the performance target was met, not just whether a change was made. Do not
invent numbers, extrapolate microbenchmarks to the whole product, or claim
that an absence of sanitizer findings proves safety.

For code shapes see [PATTERNS.md](PATTERNS.md); for verification levels see
[TESTING_AND_VERIFICATION.md](TESTING_AND_VERIFICATION.md).
