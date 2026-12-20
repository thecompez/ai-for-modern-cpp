# Performance Engineering

Canonical rules: PERF-001–PERF-041 in [CPP_ENGINEERING.md](../policy/CPP_ENGINEERING.md).
Upstream: [C++ Core Guidelines — Performance](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines?#s-performance).
See [CORE_GUIDELINES.md](CORE_GUIDELINES.md) for other rule families.
Each rule below includes an in-place worked example or engineering scenario,
with cost reasoning, preconditions and validation guidance. For extended
implementations, independent experiments and exercises, see
[PERFORMANCE_EXAMPLES.md](PERFORMANCE_EXAMPLES.md).

Code fragments are educational C++20/23 examples unless noted, not project
module templates; compile them as separate translation units with the shown
headers. Declarations illustrate interfaces, not complete programs. Commands
assume an appropriate sample application and supported toolchain. No measured
speedup or execution verification is implied by inclusion.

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
Apply [CST-001–014](CONSTRAINTS_AND_RESOURCES.md): distinguish total dataset
size from working-set size; establish the provenance and failure behavior of
actual resource protections. Do not equate a power of two or a typical input
count with an established product or memory capacity.

## PERF-041 — Internal instrumentation

Choose signals that answer a concrete question. Decide which operations
count, which clock and units apply, and how concurrent readers take snapshots.

| Kind | Example and interpretation |
|---|---|
| Cumulative counter | Successful allocations, frees, bytes allocated and released, completed tasks, cache hits/misses where available, lock waits and backend operations since reset |
| Gauge | Current outstanding bytes, queue depth or occupied resources relative to actual capacity |
| High-water mark | Maximum simultaneous live bytes over a defined interval |
| Duration | Elapsed work or contention time on a steady clock, distinguished from CPU time |
| Histogram | Bounded buckets for task latency, queue delay or allocation sizes, with explicit units and overflow bucket |

Compute throughput from completed-task deltas divided by positive elapsed
time. Separate attempted, failed and completed work. Track live bytes under
one ownership scope, account for reallocations and reset boundaries, and
never sum independent per-thread peaks into a process peak. Label sampled
or approximate readings. Unavailable counters are unknown.

**Compliant snapshot.** These values summarize one worker since startup.
Allocation and release counts cover successful operations. Byte totals cover
payloads. The peak measures live payload bytes and the duration accumulates
completed task execution time. Read the snapshot only after safe publication.
The producer must check for overflow and flag incomplete intervals.

```cpp
struct PerformanceMetrics {
    std::uint64_t allocations{};
    std::uint64_t deallocations{};
    std::uint64_t allocatedBytes{};
    std::uint64_t releasedBytes{};
    std::uint64_t peakLiveBytes{};
    std::uint64_t executedTasks{};
    std::chrono::nanoseconds executionTime{};
};
```

Keep a worker-local snapshot, publish at a safe
handoff and aggregate off the hot path. Use atomics for independent values
or a synchronized snapshot for compound invariants. Avoid false sharing.
Check enablement before collecting timestamps or formatting labels.
Bound queues, drop or sample diagnostics on overload and count losses.
Document reset, wrap/saturation, sampling bias and shutdown behavior.

**Noncompliant.** Locking a global map keyed by request ID and logging a
timestamp for every allocation distorts both timing and memory consumption.
A plain shared statistics struct also risks data races.

Test deterministic event sequences with a fake clock and sink, including
zero work, frees, reset, concurrent snapshots, overflow and exporter failure.
Compare disabled, enabled and sampled builds against the same uninstrumented
workload. Record throughput, tail latency and memory overhead separately.
See [production diagnostics](production/PRODUCTION_ENGINEERING.md).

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

**Worked example — particle layout.** Assume an integration pass reads positions and velocities but not mass or temperature. Compare the ordinary array-of-structures baseline with a structure-of-arrays candidate.


```cpp
#include <vector>

struct Particle {
    float x, y, z;
    float vx, vy, vz;
    float mass, temperature;
};

void integrate(std::vector<Particle>& particles, float dt)
{
    for (auto& p : particles) {
        p.x += p.vx * dt;
        p.y += p.vy * dt;
        p.z += p.vz * dt;
    }
}
```


The compact SoA representation from the introductory example is:


```cpp
#include <vector>

struct ParticleColumns {
    std::vector<float> x, y, z;
    std::vector<float> vx, vy, vz;
    std::vector<float> mass, temperature;
};
```


A production boundary must maintain equal column lengths and identity mappings. The [extended SoA example](PERFORMANCE_EXAMPLES.md#2-data-layout-and-memory-traffic-perf-009perf-012) encapsulates the invariant, initializes values, and exposes a checked accessor. For the compact illustration, establish all column lengths before entering the kernel; never index an unconstructed element.

**Analysis and experiment.** With four-byte floats and no padding, the full entity occupies 32 bytes while six hot fields occupy 24 bytes of logical storage. Measure actual traffic and cycles per particle with identical initial values, cold/hot cache states and varying working sets. Test empty arrays and tail sizes, and compare positions after integration under the required floating-point policy. AoS can win for full-entity access; AoSoA can balance locality and vector widths.

### PERF-010 — Minimum work

Eliminate redundant work before tuning instructions: repeated parsing, sorting, traversal, recomputation and avoidable materialization. Consider incremental updates, lazy evaluation, caching and early exits.

**Validation and trade-offs:** Prove invalidation, concurrency, exception and observable ordering semantics; account for cache footprint, hit rate and worst-case work. Fuse loops only when locality or traffic actually improves.

**Worked example — invalidation rather than recomputation.** A single-threaded derived value illustrates the dirty-flag pattern. The trivial square is used only to explain the mechanism; caching it need not be faster.


```cpp
#include <cstdint>

class DerivedValue {
public:
    void set(std::uint32_t value) noexcept
    {
        if (m_value != value) {
            m_value = value;
            m_dirty = true;
        }
    }

    [[nodiscard]] auto get() noexcept -> std::uint64_t
    {
        if (m_dirty) {
            const auto wide = static_cast<std::uint64_t>(m_value);
            m_cached = wide * wide;
            m_dirty = false;
        }
        return m_cached;
    }

private:
    std::uint32_t m_value{};
    std::uint64_t m_cached{};
    bool m_dirty{true};
};
```


Compare read/write ratios, cache footprint and recomputation latency. Test first access, repeated access and changed input; all dependencies must invalidate the cache. An asynchronous or shared implementation requires a synchronization contract, not merely a boolean flag.

### PERF-011 — Algorithm and representation

Compare asymptotic, amortized and worst-case cost and actual input distributions before choosing algorithms or containers.

**Validation and trade-offs:** Compare linear scans, flat hashing, trees and indexed storage at realistic sizes; include adversarial inputs, memory footprint and invalidation. Big-O alone is not a latency estimate.

![Algorithmic growth at n equals 100,000](assets/performance/complexity.svg)

*Illustrative operation-count expressions, not timing or exact operation counts.*

**Worked example — repeated membership queries.** Sorting once and using binary search is a candidate when data remains unchanged across many queries.


```cpp
#include <algorithm>
#include <span>
#include <vector>

[[nodiscard]] auto containsLinear(std::span<const int> values, int key)
    -> bool
{
    return std::find(values.begin(), values.end(), key) != values.end();
}

[[nodiscard]] auto containsSorted(std::span<const int> values, int key)
    -> bool
{
    // Precondition: values is sorted in ascending order.
    return std::binary_search(values.begin(), values.end(), key);
}

[[nodiscard]] auto makeSortedIndex(std::span<const int> values)
    -> std::vector<int>
{
    std::vector<int> index(values.begin(), values.end());
    std::sort(index.begin(), index.end());
    return index;
}
```


For n elements and q queries, a worst-case linear scan costs O(qn); the sorted candidate costs O(n log n + q log n) comparisons plus O(n) additional storage in this implementation. Sorting may cost more than a few contiguous scans. Include construction, updates, hit/miss ratios and representative sizes; never treat the growth illustration as a timing result.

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

**Worked example — traversal order.** Given a validated flat row-major matrix, the following reduction visits contiguous columns in the inner loop.


```cpp
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>

auto sumRows(std::span<const std::uint32_t> values,
             std::size_t rows, std::size_t cols) -> std::uint64_t
{
    if (cols != 0 && rows > values.size() / cols) {
        throw std::invalid_argument("invalid matrix shape");
    }
    if (rows * cols != values.size()) {
        throw std::invalid_argument("invalid matrix extent");
    }
    if (rows == 0 || cols == 0) {
        return 0;
    }
    // Unsigned addition has defined modulo-2^64 semantics.
    std::uint64_t total{};
    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t col = 0; col < cols; ++col) {
            total += values[row * cols + col];
        }
    }
    return total;
}
```


For a strided reference, interchange the row and column loops while retaining exactly the same extent validation and unsigned accumulation semantics. The sum is modulo 2^64; if exact arithmetic is required, prove the maximum sum or use checked accumulation. Test empty and invalid shapes and equal results, then compare bandwidth and cache/TLB events. Inspect generated code because a compiler may transform the loop. Tiling is useful when a larger kernel actually reuses data; a single reduction is not proof of a benefit.

### PERF-013 — Allocation architecture

Evaluate allocation count, size distribution and lifetime; consider reserve, small buffers, pools, slabs, arenas, bump allocation and standard polymorphic memory resources.

**Validation and trade-offs:** Preserve alignment, overflow checks, live-object construction/destruction and resource lifetime. Bound memory and define exhaustion/upstream behavior; measure retention and fragmentation as well as throughput.

**Worked example — standard arena allocation.** The following version explicitly bounds the upstream resource rather than silently allocating more heap memory.


```cpp
#include <array>
#include <cstddef>
#include <memory_resource>
#include <vector>

void process()
{
    alignas(std::max_align_t)
        std::array<std::byte, 65536> buffer;

    std::pmr::monotonic_buffer_resource arena{
        buffer.data(), buffer.size(),
        std::pmr::null_memory_resource()
    };
    std::pmr::vector<int> values{&arena};
    values.reserve(4096);

    for (int i = 0; i < 4096; ++i) {
        values.push_back(i);
    }
    // Consume values here; no reference may escape the arena.
}
```


The vector dies before the resource and buffer; allocation failure propagates as std::bad_alloc. The 64 KiB stack allocation requires an appropriate stack budget. The original two-argument resource construction uses the default upstream resource and can grow beyond the initial buffer. Select the correct exhaustion policy deliberately. Compare ordinary growth, one reserve and arena allocation; record allocation counts, peak memory, latency and failure paths. Freeing raw storage is not a substitute for object destruction.

### PERF-014 — Compile-time specialization

Move suitable invariant computation and type-based decisions to compile time; consider constexpr, consteval, constrained templates and if constexpr.

**Validation and trade-offs:** Check feature support and cost of constant evaluation, template instantiation, binary growth and instruction cache. Do not replace runtime input validation with compile-time constraints.

**Worked example — compile-time lookup table.**


```cpp
#include <array>
#include <cstddef>

consteval auto makeTable()
{
    std::array<unsigned, 256> table{};
    for (std::size_t i = 0; i < table.size(); ++i) {
        table[i] = static_cast<unsigned>(i * i);
    }
    return table;
}

inline constexpr auto squareTable = makeTable();
static_assert(squareTable[15] == 225);
```


The initializer is evaluated at compile time. A runtime lookup still requires a valid index and memory access. Compare with direct arithmetic, inspect the optimized binary and consider compilation time and instruction/data cache pressure. Use fixed-width types when numerical width is part of the contract; here the values fit even the minimum width of unsigned.

### PERF-015 — Zero-overhead abstractions

Evaluate dispatch, indirection, allocation and temporary objects in critical paths; prefer abstractions that permit useful optimization without weakening contracts.

**Validation and trade-offs:** Compare static dispatch, devirtualization, type erasure and virtual dispatch as appropriate. Keep dynamic dispatch where runtime extensibility or ABI requires it; inspect generated code and avoid indiscriminate inlining.

**Worked example — constrained static dispatch.**


```cpp
#include <concepts>

template<typename T>
concept Renderer = requires(T& value) {
    { value.render() } -> std::same_as<void>;
};

template<Renderer T>
void draw(T& renderer)
{
    renderer.render();
}
```


The concrete type is known at instantiation, allowing inlining and specialization where profitable. The concept guarantees a callable expression returning void, not a cost bound or semantic correctness. Compare equivalent virtual dispatch if runtime extension is required. Inspect generated code and binary size rather than assuming every template is faster.

### PERF-016 — Zero-copy pipelines

Avoid unnecessary copies using explicit ownership transfer, borrowing, views, copy elision, scatter/gather and shared buffers when valid.

**Validation and trade-offs:** Prove extent, lifetime, aliasing, invalidation, synchronization and async completion. Copy deliberately when isolation, locality or lifetime requires it; measure actual bytes moved.

**Worked example — owning input versus a borrowed view.** Compare alternative declarations for a synchronous read-only parser; they are alternatives, not a recommended overload set.


```cpp
#include <string>
#include <string_view>
#include <span>

namespace owning {
    void parse(std::string input);
}

namespace borrowing {
    void parse(std::string_view input);
    void process(std::span<const float> data);
}
```


Passing an lvalue string by value can copy; an rvalue may move. The view has no ownership and does not extend lifetime. If the parser queues work or retains data, it needs ownership or a documented lifetime guarantee. A string_view is not necessarily null terminated. The [extended example](PERFORMANCE_EXAMPLES.md#7-zero-copy-interfaces-perf-016) includes executable counting and reduction functions. Benchmark actual bytes copied and end-to-end cost; copying into dense storage may improve later traversal.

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

**Worked calculation.** If 90 of 100 time units can be accelerated by 10×, the candidate takes 9 + 10 = 19 units. Overall speedup is 100/19 ≈ 5.26×, not 10×. If a 2× faster kernel represents only 5% of total runtime, the modeled overall speedup is 1/(0.95 + 0.05/2) ≈ 1.026×. Prioritize measured wall-clock contributions, not line counts.

### PERF-018 — Vectorization

For current C++26 SIMD and operation-specific feature/runtime gates, apply
PERF-036–040 and [SIMD](performance/SIMD.md), [vectorization](performance/VECTORIZATION.md),
[CPU dispatch](performance/CPU_DISPATCH.md), [data layout](performance/DATA_LAYOUT.md),
and [cache optimization](performance/CACHE_OPTIMIZATION.md).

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

**Worked example — scalar source suitable for auto-vectorization.** Start with the original raw-pointer kernel. The caller must supply live, sufficiently large buffers; dst must be disjoint from each input or exactly alias it. Partial overlap with dst is excluded by this interface contract.


```cpp
#include <cstddef>

void add(float* dst, const float* a, const float* b, std::size_t count)
{
    for (std::size_t i = 0; i < count; ++i) {
        dst[i] = a[i] + b[i];
    }
}
```


A safer interface retains extents:


```cpp
#include <cstddef>
#include <span>
#include <stdexcept>

void add(std::span<float> dst,
         std::span<const float> a,
         std::span<const float> b)
{
    if (dst.size() != a.size() || dst.size() != b.size()) {
        throw std::invalid_argument("size mismatch");
    }
    // Caller contract: dst is disjoint from both inputs, or exactly aliases
    // an input; no partial overlap with dst is allowed.
    for (std::size_t i = 0; i < dst.size(); ++i) {
        dst[i] = a[i] + b[i];
    }
}
```


Extent validation is not proof of lifetime or non-overlap. No non-standard no-alias assumption is made. Inspect vectorization remarks:


```bash
clang++ -std=c++23 -O3 \
    -Rpass=loop-vectorize \
    -Rpass-missed=loop-vectorize \
    -Rpass-analysis=loop-vectorize \
    -c vector_example.cpp
```


The compiler may use runtime alias checks, vector instructions and a scalar tail. Benchmark both implementations with equal semantics and inspect the generated instructions. Test zero count, odd lengths, valid exact aliasing, misalignment relative to vector width and numerical edge cases. Do not infer 8× throughput merely from eight vector lanes.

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

**Worked example — branch versus boolean increment.** Both alternatives count elements above a threshold; the accumulator cannot exceed the input size.


```cpp
#include <cstddef>
#include <span>

auto countBranch(std::span<const int> values, int threshold)
    -> std::size_t
{
    std::size_t count{};
    for (int value : values) {
        if (value > threshold) {
            ++count;
        }
    }
    return count;
}

auto countBranchless(std::span<const int> values, int threshold)
    -> std::size_t
{
    std::size_t count{};
    for (int value : values) {
        count += (value > threshold);
    }
    return count;
}
```


Neither spelling guarantees a particular machine instruction; the compiler may generate identical vectorized code for both. Compare predictable, alternating and random distributions, cycles and branch misses. A branchless transform must not introduce an invalid access, arithmetic error or unintended side effect.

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

**Worked example — independently updated counters.**


```cpp
#include <atomic>
#include <cstdint>
#include <new>

#if defined(__cpp_lib_hardware_interference_size)
struct alignas(std::hardware_destructive_interference_size) Counter {
    std::atomic<std::uint64_t> value{0};
};
#else
// Portable fallback: no unsupported cache-line-size assumption.
struct Counter {
    std::atomic<std::uint64_t> value{0};
};
#endif

void increment(Counter& counter) noexcept
{
    counter.value.fetch_add(1, std::memory_order_relaxed);
}
```


Compare an ordinary array of atomic counters with the separated representation on supported implementations. Relaxed ordering here is only for independent statistics, not publication of other data. Thread-local accumulation followed by aggregation after join may eliminate atomic traffic entirely. Validate the final count, scale across thread counts and measure coherence events where available. The fallback remains correct but may not avoid false sharing.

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

**Engineering example — dispatch boundary.** Keep one public kernel signature and select an implementation after checking actual CPU and OS feature support. Compile specialized code in a separate target or function with supported target attributes; keep initialization and detection on a baseline ISA. Select once outside the hot loop when feasible. For x86, CPU feature bits alone are not sufficient for instructions requiring OS-managed vector state. For ARM and other targets use supported platform capability APIs. Test the fallback, every enabled backend and unsupported-feature behavior; measure dispatch overhead and actual target coverage.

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

**Worked example — optimized native build for a controlled machine.**


```bash
clang++ -std=c++23 \
    -O3 \
    -march=native \
    -flto=thin \
    -DNDEBUG \
    main.cpp -o app
```


This is a candidate configuration for a compatible compiler, architecture and linker, not a portable distribution default. On some targets another architecture-selection option is appropriate. Keep required validation independent of assert/NDEBUG. Compare O2 and O3, and evaluate native tuning, ThinLTO and PGO as separate hypotheses.

**Representative PGO workflow (Clang).**


```bash
clang++ -std=c++23 -O3 -fprofile-instr-generate main.cpp -o app-train
LLVM_PROFILE_FILE="app.profraw" ./app-train
llvm-profdata merge app.profraw -o app.profdata
clang++ -std=c++23 -O3 -fprofile-instr-use=app.profdata \
    -flto=thin main.cpp -o app-pgo
```


Train using representative workloads and validate using independent workloads; use distinct profile filenames for multiple processes when required. Optional post-link BOLT requires a supported binary format/toolchain and its own measurements. Do not enable fast-math without a reviewed numerical contract.

### PERF-023 — Performance counters

Use appropriate profiling and PMU evidence for substantial CPU-bound optimization when available; distinguish frontend, backend, memory, synchronization and I/O limits.

**Validation and trade-offs:** Record tool, event definitions, hardware, units and sampling/multiplexing limits. IPC alone is not a speed metric; unavailable counters must be reported, not invented.

**Worked example — Linux performance counters and call stacks.**


```bash
perf stat -r 10 \
    -e cycles,instructions,cache-references,cache-misses,branches,branch-misses \
    -- ./app

perf record -g -- ./app
perf report
```


Use available PMU events and permissions. Build with suitable debug information and unwinding support for the chosen profiling mode. Generic cache events differ across machines; verify event definitions. Interpret IPC = instructions/cycles only for comparable counting scopes; higher IPC does not alone prove lower latency. Identify hot functions, then distinguish compute, memory, frontend, synchronization and I/O bottlenecks. Record workload arguments and sampling limitations.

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

**Worked budget example (synthetic, not a recommendation).** A service may establish separate budgets for median latency, P99 latency, throughput, peak memory and hot-path allocation counts. For a 110 µs absolute latency limit, 124 µs exceeds the limit by 14 µs, or 12.7%. Compare to both the service budget and a recorded accepted baseline. Use repeated independent samples, sufficient tail observations and noise-aware gates; ordinary unit tests should assert behavior, not unstable wall-clock thresholds.

### PERF-025 — Safety and correctness

Never trade defined behavior, lifetime, bounds, synchronization, security checks or required numerical semantics for performance.

**Validation and trade-offs:** Use applicable negative tests, differential tests, sanitizers and static analysis; report coverage limits. No finding does not prove absence of UB; separate sanitized from optimized benchmark builds.

**Worked example — separate correctness build.**


```bash
clang++ -std=c++23 -O1 -g \
    -fsanitize=address,undefined \
    -fno-omit-frame-pointer \
    main.cpp -o app_sanitized
./app_sanitized
```


Run representative and adversarial inputs, not only startup. TSan normally requires a separate build; MSan needs an appropriate instrumented environment. These builds have different overhead and cannot substitute for comparable optimized performance builds. Review integer overflow, lifetime, range validity, aliasing and data races manually as well. Never weaken the required contract to make a benchmark look faster.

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

**Worked calculation — vector addition.** If each element performs one floating-point addition and ideally reads two 4-byte inputs and writes one 4-byte output across the chosen boundary, the simplified arithmetic intensity is 1/12 FLOP/byte. At a hypothetical sustained bandwidth of 100 GB/s the modeled ceiling is about 8.33 GFLOP/s. Write allocation, cache reuse and non-temporal stores can change the traffic; the 12-byte model is an assumption, not an observed counter value. Compare achieved useful throughput against a consistent ceiling and report the assumptions.

### PERF-027 — Scientific benchmarking

Require equivalent semantics and representative optimized baseline/candidate workloads before asserting speedups; retain reproducible commands and raw or summarized samples.

**Validation and trade-offs:** Record compiler/STL/flags, machine/OS, workload sizes/distributions, warmup, repetitions, dispersion, thermal/frequency conditions and output validation. Prevent dead-code elimination; distinguish micro, component, end-to-end and stress benchmarks.

First compare results and failure behavior against an independent oracle.
Build baseline and candidate in Release with comparable flags and inputs.
Keep setup outside timing unless it belongs to the measured operation.
Consume results observably and inspect optimized code when elimination is
plausible. Separate cold starts from warmed steady state. Interleave trials
where useful, retain raw samples, report dispersion and investigate effects
smaller than measurement noise. Include allocations and bytes, throughput
and latency percentiles where relevant. Record target CPU, OS, toolchain,
library, revisions, flags, dataset or seed, commands and rerun threshold.
Gate regressions on a stable runner under PERF-024. A smaller type or an
intrinsic alone is insufficient evidence.

**Worked example — Google Benchmark.** External dependency; not required by the repository's normal build.


```cpp
#include <benchmark/benchmark.h>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

static void BM_Sum(benchmark::State& state)
{
    std::vector<int> values(static_cast<std::size_t>(state.range(0)), 1);
    for (auto _ : state) {
        benchmark::DoNotOptimize(values.data());
        benchmark::ClobberMemory();
        const auto result =
            std::accumulate(values.begin(), values.end(), std::int64_t{0});
        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(BM_Sum)->RangeMultiplier(4)->Range(256, 1048576);
BENCHMARK_MAIN();
```


For a configured benchmark library, collect repeated results with a command such as:


```bash
./benchmark_app --benchmark_repetitions=10 --benchmark_out=results.json --benchmark_out_format=json
```


The fixture measures warm reduction; vector construction is outside the timed loop. The optimizer barriers are not a correctness oracle. Verify expected sums separately, inspect generated code when needed and compare equivalent baseline/candidate kernels under identical settings. Record raw samples and variability; include end-to-end tests before claiming product-level speedup.

### PERF-028 — Kernel and asynchronous I/O

Evaluate syscall batching, event-driven I/O, scatter/gather, memory mapping, network round trips, OS scheduling and specialized kernel interfaces when relevant.

**Validation and trade-offs:** Preserve resource limits, cancellation, partial I/O, deadlines and error handling; compare under representative concurrency. Kernel bypass requires explicit deployment/security justification; keep platform adapters.

**Worked engineering scenario.** A network service that sends many small fragments may replace multiple writes with a bounded scatter/gather operation where the OS supports it. Preserve ordering and partial-write handling, cancellation, deadlines and backpressure. Compare syscalls/request, CPU time, bytes/sec and P99 latency at representative concurrency. A faster syscall microbenchmark cannot establish a faster service; kernel bypass requires an explicit operational and security justification.

### PERF-029 — GPU and heterogeneous compute

Consider accelerators only when workload parallelism and data reuse justify offload; account for transfers, synchronization, dispatch and device memory.

**Validation and trade-offs:** Compare full pipeline latency and throughput with optimized CPU baseline; validate precision, device availability, fallback and error handling. Do not assume GPU wins on small workloads.

**Worked engineering scenario.** For a batch kernel, compare total CPU time with host-to-device transfer + dispatch + device execution + synchronization + result transfer. Overlapping stages may change the critical path; measure it rather than adding all durations blindly. Test small and large batches, device loss, precision and CPU fallback. Unified memory does not imply zero migration or synchronization cost.

### PERF-030 — Energy efficiency

Evaluate energy per unit of useful work, power and thermal limits where product requirements or workload warrant it.

**Validation and trade-offs:** Record energy measurement source and workload; compare joules per operation alongside latency and throughput. Distinguish measured power from estimates and control thermal throttling.

**Worked calculation (hypothetical).** A 20 W average incremental power draw over 2 s for 1,000 completed operations is 40 J, or 0.04 J/operation. A 30 W candidate completing the same work in 1 s uses 30 J, or 0.03 J/operation. State whether power is whole-system, package or incremental and compare the same work and measurement boundary. Report throughput, latency and thermal conditions alongside energy.

### PERF-031 — Startup and binary footprint

Evaluate initialization, loading, dependency cost, code layout and instruction-cache pressure where startup or footprint matters.

**Validation and trade-offs:** Measure cold/warm startup, binary sections, page faults and working set; defer initialization only if semantics and first-use latency remain acceptable. Avoid template/inlining bloat without benefit.

**Worked engineering scenario.** Moving a large table from eager startup initialization to lazy initialization can lower time-to-ready while increasing first-use latency and contention. Measure cold start, warm start and first request separately. Keep failure behavior and thread-safe initialization intact; do not move cost outside the measured window and call it removed. Inspect binary sections and page faults when footprint is material.

### PERF-032 — Real-time and tail latency

Honor explicit real-time deadlines and jitter/tail budgets; distinguish hard guarantees from statistical observations.

**Validation and trade-offs:** Measure p50/p95/p99/p99.9 with adequate samples, overload and cancellation; avoid coordinated omission. Analyze worst-case blocking, allocation, scheduling and page faults; a benchmark alone cannot prove a hard deadline.

**Worked engineering scenario.** A handler with a 5 ms P99 target and bounded queue must account for queue wait, scheduling, processing and downstream I/O. Measure arrivals independently of completions when modeling offered load; otherwise coordinated omission may hide overload. Use bounded queues, explicit overload behavior and cancellation. Percentiles are statistical observations, not a proof of a hard deadline.

### PERF-033 — Serialization and numerical contracts

Evaluate compact representations, parsing, serialization, precision and numerical stability as part of the complete data pipeline.

**Validation and trade-offs:** Preserve format compatibility, endianness, alignment, hostile-input validation, overflow and error bounds. Compare meaningful accuracy and throughput; do not silently reduce precision or use unsafe bit reinterpretation.

**Worked example — bounded endian-aware decoding.**


```cpp
#include <climits>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

static_assert(CHAR_BIT == 8, "wire format requires octets");

[[nodiscard]] auto readU32BE(std::span<const std::byte> bytes)
    -> std::optional<std::uint32_t>
{
    if (bytes.size() < 4) {
        return std::nullopt;
    }
    std::uint32_t value{};
    for (std::size_t i = 0; i < 4; ++i) {
        value = static_cast<std::uint32_t>(
            (value << 8) | std::to_integer<std::uint32_t>(bytes[i]));
    }
    return value;
}
```


This reads the first four octets on targets with eight-bit bytes; it does not assume native endian, pointer alignment or object lifetime for a reinterpreted integer. Test truncated inputs and known wire vectors. If adopting a faster target-specific decoder, preserve exact format semantics and compare realistic packet sizes. Numerical kernels similarly need explicit precision and error bounds before reassociation or approximate arithmetic.

### PERF-034 — Dependency and build cost

Audit dependencies, compilation scalability and link-time/resource costs where relevant; avoid unnecessary libraries, instantiation and rebuild work.

**Validation and trade-offs:** Measure clean/incremental build time and memory separately from runtime; preserve module architecture, feature support and reproducibility. Do not trade correctness or maintainability for unsupported claims.

**Worked engineering scenario.** Before adding a large dependency for a small hot kernel, compare clean/incremental build time, peak build memory, binary size, deployment cost and measured runtime. A header-heavy template dependency may multiply instantiations; a module boundary or explicit instantiation may reduce repeated work. Preserve the existing repository module contract and verify the actual supported compiler matrix.

### PERF-035 — Continuous optimization and portability

For explicit performance work iterate baseline, profile, hypothesis, scoped change, correctness verification and comparable measurements until the target is met, gains saturate or a stated resource/verification constraint is reached.

**Validation and trade-offs:** Revalidate affected target configurations, maintainability, API/ABI and trade-offs. Revert or reject changes without justified benefit; report remaining bottlenecks and NOT VERIFIED surfaces. No unbounded optimization loop.

**Worked acceptance decision.** Suppose a measured hot-path change meets its throughput target but violates the P99 budget on another supported platform. It is not an unconditional win. Reject it, narrow its supported dispatch scope with an explicit valid fallback, or investigate the regression. Stop when acceptance criteria are met, meaningful gains saturate or a documented resource/verification constraint is reached. Keep the reproducible workload and report any NOT VERIFIED surfaces.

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
