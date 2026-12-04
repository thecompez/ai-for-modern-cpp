# Performance Engineering

Canonical rules: PERF-001–PERF-035 in [AGENTS.md](../../AGENTS.md).
Upstream: [C++ Core Guidelines — Performance](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines?#s-performance).
See [CORE_GUIDELINES.md](CORE_GUIDELINES.md) for other rule families.
For textbook-style worked examples, code, cost models, experiments and exercises, see
[PERFORMANCE_EXAMPLES.md](PERFORMANCE_EXAMPLES.md).

The diagrams below are conceptual teaching aids. Numeric examples are explicitly
hypothetical; none constitutes a measured project benchmark. SVG illustrations
are self-contained and Mermaid flows render on GitHub.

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

### Optimization decision loop

```mermaid
flowchart TD
    A[Define workload and target] --> B[Measure baseline]
    B --> C[Profile and identify bottleneck]
    C --> D[Choose smallest justified change]
    D --> E{Correctness and safety pass?}
    E -->|No| F[Fix or revert]
    F --> C
    E -->|Yes| G[Benchmark equivalent workloads]
    G --> H{Target met or gains saturated?}
    H -->|No, budget remains| C
    H -->|Yes or task constraint reached| I[Report evidence and limitations]
```

Stop at a justified target, saturation or stated resource constraint; never invent evidence or optimize indefinitely.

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

## Extreme Performance Engineering (PERF-009–PERF-035)

The canonical IDs extend rather than replace PERF-001 through PERF-008.
Assess applicability during design; apply intrusive techniques only with evidence.
For explicit optimization, iterate measurement, diagnosis, implementation and
validation within the task budget. Correctness, safety and required semantics
are constraints, not trade-offs to waive. No language, flag or technique is
universally fastest.

### PERF-009 — Data-oriented architecture

Evaluate AoS, SoA, AoSoA, hot/cold splitting and dense or indexed storage according to actual access patterns; preserve ownership, alignment and ABI.

**Validation and trade-offs:** Measure working-set size, useful bytes per cache line and end-to-end traversal; AoS can win when complete entities are consumed. Do not assume ECS or packed layouts are inherently faster.

![AoS versus SoA memory layout](assets/performance/data-layout.svg)

*Conceptual layout; actual padding, cache lines and workload determine benefit.*

**Engineering interpretation.** AoS groups all fields of an entity; SoA groups
individual fields across entities; AoSoA uses blocks of field arrays to balance
vectorization and locality. If an illustrative particle has eight 32-bit fields
(32 bytes with no padding) but a pass reads only six position/velocity fields
(24 bytes), the logical hot-data footprint is 25% smaller with a separated
layout. This is not a prediction of DRAM traffic or a 25% runtime improvement:
write allocation, cache reuse, padding, traversal order, and allocation
overhead change the actual cost. Measure bytes transferred, cache misses,
cycles per particle and end-to-end frame time. Retain stable identity and
validate updates across all parallel arrays.

### PERF-010 — Minimum work

Eliminate redundant work before tuning instructions: repeated parsing, sorting, traversal, recomputation and avoidable materialization. Consider incremental updates, lazy evaluation, caching and early exits.

**Validation and trade-offs:** Prove invalidation, concurrency, exception and observable ordering semantics; account for cache footprint, hit rate and worst-case work. Fuse loops only when locality or traffic actually improves.

### PERF-011 — Algorithm and representation

Compare asymptotic, amortized and worst-case cost and actual input distributions before choosing algorithms or containers.

**Validation and trade-offs:** Compare linear scans, flat hashing, trees and indexed storage at realistic sizes; include adversarial inputs, memory footprint and invalidation. Big-O alone is not a latency estimate.

![Algorithmic growth at n equals 100,000](assets/performance/complexity.svg)

*Illustrative operation-count expressions, not timing or exact operation counts.*

### PERF-012 — Cache and data movement

Minimize unnecessary traffic, pointer chasing and working-set size; consider traversal order, tiling, fusion, reuse and hot/cold splitting.

**Validation and trade-offs:** Measure cache/TLB behavior and bytes transferred. Prefetching, compression and alignment may increase work, footprint or contention; verify bounds and valid object representation.

![Conceptual memory hierarchy](assets/performance/memory-hierarchy.svg)

*Relative ordering is illustrative; actual latencies, levels and topology depend on the target.*

**Engineering interpretation.** Spatial locality reduces the number of cache
lines touched; temporal locality reuses a line before eviction. A cache line
is the relevant transfer/coherence unit on many CPUs, but its size and the
cache hierarchy must be established for each target. A tiled matrix traversal
should choose a tile working set from measured cache behavior, not a universal
tile constant. Separate compulsory, capacity and conflict misses where useful;
also inspect TLB pressure, hardware prefetch behavior and bandwidth saturation.
A compact representation can trade fewer memory transfers for extra decoding.

### PERF-013 — Allocation architecture

Evaluate allocation count, size distribution and lifetime; consider reserve, small buffers, pools, slabs, arenas, bump allocation and standard polymorphic memory resources.

**Validation and trade-offs:** Preserve alignment, overflow checks, live-object construction/destruction and resource lifetime. Bound memory and define exhaustion/upstream behavior; measure retention and fragmentation as well as throughput.

### PERF-014 — Compile-time specialization

Move suitable invariant computation and type-based decisions to compile time; consider constexpr, consteval, constrained templates and if constexpr.

**Validation and trade-offs:** Check feature support and cost of constant evaluation, template instantiation, binary growth and instruction cache. Do not replace runtime input validation with compile-time constraints.

### PERF-015 — Zero-overhead abstractions

Evaluate dispatch, indirection, allocation and temporary objects in critical paths; prefer abstractions that permit useful optimization without weakening contracts.

**Validation and trade-offs:** Compare static dispatch, devirtualization, type erasure and virtual dispatch as appropriate. Keep dynamic dispatch where runtime extensibility or ABI requires it; inspect generated code and avoid indiscriminate inlining.

### PERF-016 — Zero-copy pipelines

Avoid unnecessary copies using explicit ownership transfer, borrowing, views, copy elision, scatter/gather and shared buffers when valid.

**Validation and trade-offs:** Prove extent, lifetime, aliasing, invalidation, synchronization and async completion. Copy deliberately when isolation, locality or lifetime requires it; measure actual bytes moved.

### PERF-017 — Hot-path prioritization

Use measured execution frequency and cost to prioritize critical paths and distinguish local improvements from end-to-end impact.

**Validation and trade-offs:** Use Amdahl's law as a model, not a guarantee. Separate startup, steady-state, cold/warm and failure paths; consider total CPU time and latency distributions.

![Amdahl's law example](assets/performance/amdahl.svg)

*Hypothetical 90% hot path with 10× local speedup yields approximately 5.26× overall.*

**Derivation.** For a fixed workload, with optimizable fraction $f$ and local
speedup $s$, overall speedup is $S=1/((1-f)+f/s)$. For $f=0.9$ and $s=10$,
the normalized candidate time is $0.1+0.9/10=0.19$; $S=5.263$. Even infinite
local speedup leaves the unchanged 10%, so this model bounds the overall
speedup at 10×. Re-profile after each improvement because the dominant cost
can migrate. Do not apply fixed-workload Amdahl assumptions blindly to changing
workload sizes or parallel scaling.

### PERF-018 — Vectorization

Investigate compiler auto-vectorization first; consider portable SIMD, then ISA-specific intrinsics or assembly only when justified.

**Validation and trade-offs:** Inspect optimization reports and assembly; verify aliasing, alignment, tails, feature detection, floating-point behavior and scalar equivalence. Check supported C++/STL versions and compare across target CPUs.

![Scalar versus eight-lane SIMD](assets/performance/simd.svg)

*Conceptual instruction width, not a measured speedup.*

**Implementation strategy.** Start with a straightforward contiguous loop
and use compiler optimization remarks to identify legality or profitability
barriers. A 256-bit vector can hold eight 32-bit values, but lane count is not
a throughput guarantee. Loop-carried dependencies, alias checks, load/store
bandwidth, remainder handling, frequency changes and instruction throughput
may dominate. Test zero-length, non-multiple-of-width and misaligned inputs;
test overlapping buffers according to the actual interface contract. If using
a no-alias or alignment assumption, prove it for every call before applying it.
Compare scalar and vector outputs under the required numerical tolerance.

### PERF-019 — Microarchitecture

Evaluate branch prediction, dependency chains, instruction-level and memory-level parallelism, loop transformations and execution resource pressure.

**Validation and trade-offs:** Use counters and generated code; branchless execution can perform unnecessary work, unrolling can inflate code, and software prefetch can harm caches. Never invent compiler assumptions.

![Correct versus incorrect branch prediction](assets/performance/branch-prediction.svg)

*Simplified pipeline; speculation and recovery vary across processors.*

**Engineering interpretation.** A wrong-path prediction discards speculative
work and redirects the front end. Cost varies by CPU and surrounding
dependencies. Branchless transformations may execute both sides, increase
register pressure or introduce invalid loads; conditional expressions must
not change observable effects. Compare branch misses, instructions, cycles
and latency across predictable, random and adversarial input distributions.
Instruction-level parallelism improves when independent work is available;
unrolling is useful only if register and instruction-cache costs remain
acceptable.

### PERF-020 — Concurrency and coherence

Design around ownership, bounded parallelism, contention and cache coherence; consider sharding, batching, work stealing, SPSC/MPSC queues and false sharing.

**Validation and trade-offs:** Measure scaling, queue depth, wakeups and tail latency. Lock-free/wait-free claims require a progress proof, valid atomic memory orders and reclamation; compare against simple locks and account for backpressure.

![Shared versus isolated cache lines](assets/performance/false-sharing.svg)

*Illustration of cache-coherence contention between independently written values.*

**Engineering interpretation.** False sharing occurs when independent writers
modify different objects in the same coherence unit. Even with correct atomic
operations, ownership of the cache line can migrate between cores. Prefer
ownership partitioning or per-thread accumulation where semantics permit;
consider separation using supported interference-size constants or a verified
target-specific layout. Measure throughput versus thread count and coherence
events where available. Padding increases working set and can worsen locality.
It does not repair a C++ data race; memory ordering and lifetime still require
a correctness argument.

### PERF-021 — Hardware and topology

Evaluate ISA, cache geometry, heterogeneous cores, SMT, NUMA placement, affinity and memory topology for actual deployment targets.

**Validation and trade-offs:** Isolate specialized backends; verify CPU and OS feature support, portable fallback or explicit restriction. Measure remote-memory traffic and scaling; do not hardcode cache line sizes or pin threads without evidence.

```mermaid
flowchart TD
    API[Stable C++ interface] --> Detect[CPU and OS feature detection]
    Detect --> Scalar[Scalar fallback]
    Detect --> AVX2[AVX2 backend]
    Detect --> AVX512[AVX-512 backend]
    Detect --> NEON[ARM NEON backend]
```

Only compile and select supported backends; verify equivalent results and dispatch overhead.

### PERF-022 — Compiler and binary optimization

Compare supported optimization levels, target tuning, LTO/ThinLTO, representative PGO and post-link optimization such as BOLT on supported targets.

**Validation and trade-offs:** Keep target-local settings and reproducible profiles. Check code size, cold paths, build cost, deployment ISA and numerical semantics. Never enable fast-math or native-only ISA globally without a compatible contract.

```mermaid
flowchart TD
    Source[Modern C++ source] --> Base[Optimized baseline]
    Base --> LTO[Evaluate LTO or ThinLTO]
    LTO --> Instrument[Instrumented build]
    Instrument --> Profile[Representative workload profiles]
    Profile --> PGO[PGO rebuild]
    PGO --> Post[Optional supported post-link optimization]
    Post --> Validate[Correctness and comparable benchmarks]
```

The stages are candidates to evaluate, not mandatory flags or a guaranteed improvement.

### PERF-023 — Performance counters

Use appropriate profiling and PMU evidence for substantial CPU-bound optimization when available; distinguish frontend, backend, memory, synchronization and I/O limits.

**Validation and trade-offs:** Record tool, event definitions, hardware, units and sampling/multiplexing limits. IPC alone is not a speed metric; unavailable counters must be reported, not invented.

### PERF-024 — Regression budgets

Define workload-specific performance budgets and regression gates for critical paths; preserve latency, throughput, memory, allocation and other relevant metrics.

**Validation and trade-offs:** Use stable dedicated runners, repeated samples, noise-aware tolerances and baseline revisions; do not hardcode universal percentages or fail ordinary unit tests on noisy timing.

![Hypothetical performance regression across commits](assets/performance/regression.svg)

*Synthetic values only; budgets must reflect workload and measurement noise.*

**Regression analysis.** For a lower-is-better metric the relative change is
$100(C-B)/B$, where $B>0$ is baseline and $C$ is candidate. The chart shows
a synthetic budget breach at C5: 124 µs versus a 110 µs absolute budget
(+12.7%). An absolute service budget is distinct from a relative regression
threshold against the previous accepted baseline. Use representative load,
a defined percentile, multiple independent repetitions, dispersion or confidence
intervals as appropriate, and a noise-aware decision policy. Do not infer
statistical significance from a single illustrative point. Preserve the
benchmark configuration and baseline revision for reproducibility.

### PERF-025 — Safety and correctness

Never trade defined behavior, lifetime, bounds, synchronization, security checks or required numerical semantics for performance.

**Validation and trade-offs:** Use applicable negative tests, differential tests, sanitizers and static analysis; report coverage limits. No finding does not prove absence of UB; separate sanitized from optimized benchmark builds.

### PERF-026 — Hardware ceilings

For critical kernels estimate applicable empirical or theoretical ceilings and identify distance to the bottleneck limit; do not claim universal optimality.

**Validation and trade-offs:** For arithmetic kernels use Roofline min(peak compute, bandwidth × arithmetic intensity) with consistent units and memory level; for dependent loads use latency/critical-path bounds, and for I/O use measured device/network limits. State assumptions and uncertainty.

![Illustrative Roofline model](assets/performance/roofline.svg)

*Hypothetical compute ceiling and bandwidth; the crossover is 10 FLOP/byte in this example.*

**Derivation and limits.** In the Roofline model, arithmetic intensity
$I=W/Q$ is the number of relevant floating-point operations $W$ per byte $Q$
transferred across the chosen memory boundary. With bandwidth $B$ in GB/s
and compatible compute ceiling $P_{peak}$ in GFLOP/s, the modeled bound is
$P\leq\min(P_{peak},BI)$. In the hypothetical illustration, the crossover is
$1000/100=10$ FLOP/byte; at 2 FLOP/byte the modeled ceiling is 200 GFLOP/s,
and at 20 FLOP/byte it is 1000 GFLOP/s. The linear plot is a teaching view;
log-log Roofline charts are also common.

Use a sustained bandwidth measurement at the relevant memory level and a
compute ceiling with matching precision, ISA, core count and operation-count
convention (including FMA counting). For instance, a measured 150 GFLOP/s
under a modeled 200 GFLOP/s ceiling would represent 75% of that ceiling, not
75% of all possible hardware performance. Latency, dependency chains,
instruction mix and scheduling may impose tighter bounds. A different
algorithm may change both $W$ and $Q$; the model does not prove global
optimality or that another language cannot outperform the implementation.

### PERF-027 — Scientific benchmarking

Require equivalent semantics and representative optimized baseline/candidate workloads before asserting speedups; retain reproducible commands and raw or summarized samples.

**Validation and trade-offs:** Record compiler/STL/flags, machine/OS, workload sizes/distributions, warmup, repetitions, dispersion, thermal/frequency conditions and output validation. Prevent dead-code elimination; distinguish micro, component, end-to-end and stress benchmarks.

### PERF-028 — Kernel and asynchronous I/O

Evaluate syscall batching, event-driven I/O, scatter/gather, memory mapping, network round trips, OS scheduling and specialized kernel interfaces when relevant.

**Validation and trade-offs:** Preserve resource limits, cancellation, partial I/O, deadlines and error handling; compare under representative concurrency. Kernel bypass requires explicit deployment/security justification; keep platform adapters.

### PERF-029 — GPU and heterogeneous compute

Consider accelerators only when workload parallelism and data reuse justify offload; account for transfers, synchronization, dispatch and device memory.

**Validation and trade-offs:** Compare full pipeline latency and throughput with optimized CPU baseline; validate precision, device availability, fallback and error handling. Do not assume GPU wins on small workloads.

### PERF-030 — Energy efficiency

Evaluate energy per unit of useful work, power and thermal limits where product requirements or workload warrant it.

**Validation and trade-offs:** Record energy measurement source and workload; compare joules per operation alongside latency and throughput. Distinguish measured power from estimates and control thermal throttling.

### PERF-031 — Startup and binary footprint

Evaluate initialization, loading, dependency cost, code layout and instruction-cache pressure where startup or footprint matters.

**Validation and trade-offs:** Measure cold/warm startup, binary sections, page faults and working set; defer initialization only if semantics and first-use latency remain acceptable. Avoid template/inlining bloat without benefit.

### PERF-032 — Real-time and tail latency

Honor explicit real-time deadlines and jitter/tail budgets; distinguish hard guarantees from statistical observations.

**Validation and trade-offs:** Measure p50/p95/p99/p99.9 with adequate samples, overload and cancellation; avoid coordinated omission. Analyze worst-case blocking, allocation, scheduling and page faults; a benchmark alone cannot prove a hard deadline.

### PERF-033 — Serialization and numerical contracts

Evaluate compact representations, parsing, serialization, precision and numerical stability as part of the complete data pipeline.

**Validation and trade-offs:** Preserve format compatibility, endianness, alignment, hostile-input validation, overflow and error bounds. Compare meaningful accuracy and throughput; do not silently reduce precision or use unsafe bit reinterpretation.

### PERF-034 — Dependency and build cost

Audit dependencies, compilation scalability and link-time/resource costs where relevant; avoid unnecessary libraries, instantiation and rebuild work.

**Validation and trade-offs:** Measure clean/incremental build time and memory separately from runtime; preserve module architecture, feature support and reproducibility. Do not trade correctness or maintainability for unsupported claims.

### PERF-035 — Continuous optimization and portability

For explicit performance work iterate baseline, profile, hypothesis, scoped change, correctness verification and comparable measurements until the target is met, gains saturate or a stated resource/verification constraint is reached.

**Validation and trade-offs:** Revalidate affected target configurations, maintainability, API/ABI and trade-offs. Revert or reject changes without justified benefit; report remaining bottlenecks and NOT VERIFIED surfaces. No unbounded optimization loop.

### Engineering priorities

```mermaid
flowchart TD
    C[Correctness and required semantics] --> S[Safety and security constraints]
    S --> P[Performance targets]
    P --> M[Maintainability and portability within requirements]
    M --> E[Measured acceptance]
```

Correctness, safety and required portability are constraints, not optional costs to discard.

## Visual Engineering And Evidence Quality

Treat engineering diagrams as part of the documentation contract, not decoration.

- Give every figure a title, accessible description, explicit units and
  clear distinction between conceptual, synthetic and measured data.
- Reserve separate regions for legends, annotations, axis labels and data
  marks. No text may intersect a plotted curve, threshold, gridline or
  unrelated shape. Preserve intentional text inside diagram nodes.
- Stacked bars MUST have a continuous silhouette: only external corners may
  be rounded; internal segment boundaries must be straight, contiguous and
  free from gaps or accidental outlines. Preserve the same scale across bars.
- Keep mathematical geometry consistent with the displayed data, use
  sufficient padding, readable contrast and predictable typography.
- Review rendered diagrams at normal and reduced display widths; inspect
  long labels, clipping, overlaps and numeric alignment. Source inspection
  and file-existence checks do not prove rendering quality.
- Do not claim a visual check was completed unless the actual rendered
  output was inspected. Record unavailable visual evidence as NOT VERIFIED.

## Practical Models And Tooling

- Amdahl: speedup = 1 / ((1 - f) + f / s), for fixed workload and assumed fraction f and local speedup s.
- Roofline: use sustained bandwidth and compatible compute precision; distinguish cache and DRAM traffic. Report the measured-to-ceiling ratio only when the model is applicable.
- Clang vectorization diagnostics: `-Rpass=loop-vectorize`, `-Rpass-missed=loop-vectorize`, `-Rpass-analysis=loop-vectorize`.
- Linux example: `perf stat -r 10 -e cycles,instructions,branches,branch-misses,cache-misses -- ./app`; select available events and representative arguments.
- PGO: instrument with `-fprofile-instr-generate`, collect representative workloads, merge with `llvm-profdata merge`, rebuild with `-fprofile-instr-use`; evaluate LTO and post-link optimization independently.
- Use Instruments, ETW/WPA, VTune, uProf, LLVM MCA or Google Benchmark as appropriate; static machine-code models are not real execution measurements.

References: [LLVM vectorizers](https://llvm.org/docs/Vectorizers.html), [ThinLTO](https://clang.llvm.org/docs/ThinLTO.html), [Clang user manual](https://clang.llvm.org/docs/UsersManual.html), [BOLT](https://github.com/llvm/llvm-project/tree/main/bolt), [Google Benchmark](https://github.com/google/benchmark), [Agner Fog optimization manuals](https://www.agner.org/optimize/), [Roofline model](https://doi.org/10.1145/1498765.1498785).

## Reporting

Record baseline/candidate revisions, commands, configuration, workload,
sample count and measured results (with units and dispersion), correctness
tests, costs/trade-offs and remaining NOT VERIFIED surfaces. Report whether
the performance target was met, not just whether a change was made. Do not
invent numbers, extrapolate microbenchmarks to the whole product, or claim
that an absence of sanitizer findings proves safety.

For code shapes see [PATTERNS.md](PATTERNS.md); for verification levels see
[TESTING_AND_VERIFICATION.md](TESTING_AND_VERIFICATION.md).
