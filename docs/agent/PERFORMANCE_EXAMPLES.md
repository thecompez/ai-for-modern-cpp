# Performance Engineering: Worked Examples

Companion to [Performance Engineering](PERFORMANCE.md) and the canonical
[PERF-001–PERF-035 rules](../policy/CPP_ENGINEERING.md). This chapter is for human engineers
and AI coding agents. Its organization follows the engineering textbook pattern:
problem definition, cost model, reference implementation, candidate, assumptions,
validation, limitations, and exercises. It does not claim measured speedups.

The main guide now includes the introductory examples in context beside each
rule. Use this companion for longer implementations and independent exercises;
its examples are intentionally not a replacement for the main rule explanations.

## 1. How to use this chapter

All snippets marked C++ are standalone educational fragments using C++20
language/library facilities unless noted. Add the stated headers and compile
as an independent translation unit. They are not project-owned module templates
and do not override the repository's module architecture. Illustrative examples
are not production-ready drop-ins. Invalid examples are explicitly marked in
prose. The Google Benchmark example has an external dependency; it is not a
new dependency of this repository.

For each experiment record the hardware, operating system, compiler and STL,
optimization flags, workload, input sizes/distributions, correctness oracle,
sample count, variability and raw results. Compare equivalent semantics before
comparing timings. Report unknown or unexecuted results as NOT VERIFIED.

## 2. Data layout and memory traffic (PERF-009–PERF-012)

**Problem.** Update a large set of particles; the hot operation accesses only
positions and velocities, not mass or temperature. Assume no structural
mutation while updating and identical initial values.

**Reference: AoS.**

```cpp
#include <vector>

struct Particle
{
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

**Candidate: SoA.** Construct every column with the same size and keep storage
private so the invariant cannot be invalidated by callers.

```cpp
#include <array>
#include <cstddef>
#include <vector>

class Particles
{
public:
    explicit Particles(std::size_t count)
        : m_x(count),
          m_y(count),
          m_z(count),
          m_vx(count),
          m_vy(count),
          m_vz(count),
          m_mass(count),
          m_temperature(count)
    {
    }

    Particles(const Particles&) = delete;
    auto operator=(const Particles&) -> Particles& = delete;
    Particles(Particles&&) = delete;
    auto operator=(Particles&&) -> Particles& = delete;

    void setPositionVelocity(std::size_t i, float x, float y, float z,
                             float vx, float vy, float vz)
    {
        m_x.at(i) = x;
        m_y[i] = y;
        m_z[i] = z;
        m_vx[i] = vx;
        m_vy[i] = vy;
        m_vz[i] = vz;
    }

    [[nodiscard]] auto position(std::size_t i) const -> std::array<float, 3>
    {
        return {m_x.at(i), m_y[i], m_z[i]};
    }

    void integrate(float dt)
    {
        for (std::size_t i = 0; i < m_x.size(); ++i) {
            m_x[i] += m_vx[i] * dt;
            m_y[i] += m_vy[i] * dt;
            m_z[i] += m_vz[i] * dt;
        }
    }

private:
    std::vector<float> m_x, m_y, m_z;
    std::vector<float> m_vx, m_vy, m_vz;
    std::vector<float> m_mass, m_temperature;
};
```

With eight 4-byte fields and no padding, the logical source footprint is 32
bytes per particle for AoS versus 24 bytes of hot fields for SoA. The reduction
is 25% in logical hot-data size, not a measurement of DRAM traffic. Stores,
write allocation, multiple streams, cache reuse and vectorization matter.
AoSoA is another candidate: choose a block length from measured vector width,
cache behavior and remainder cost, not from an arbitrary constant.

**Experiment.** Initialize both representations identically (including nonzero
velocities), compare output values with the required floating-point policy,
then test small cache-resident and larger memory-resident sizes. Exclude
construction from steady-state timing only when the real workload excludes it.
Report cycles/particle, bytes transferred if measurable, throughput and memory.
Full-entity iteration may favor AoS. Use setPositionVelocity to initialize and position to check the candidate.
The example deliberately disables copy and move: memberwise copy assignment
could leave column sizes inconsistent on allocation failure, and independent
moved-from columns need not preserve the invariant. A production container
may support these operations with an explicit invariant-preserving design.

## 3. Remove redundant work before tuning instructions (PERF-010/011)

**Problem.** Recompute a derived value only when an input changes. This simple
single-threaded example has exact integral semantics; the setter is the only
mutation path.

```cpp
#include <cstdint>

class DerivedValue
{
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

This is a model of invalidation, not a claim that caching one integer multiply
is profitable. In a real system, the computation may be expensive or depend
on several inputs. Each dependency must participate in invalidation. Shared
concurrent access needs synchronization or confinement; a dirty flag alone
is not a publication protocol.

**Experiment.** Compare the uncached and cached versions with read/write
ratios of 1:1, 10:1 and 100:1. Include cache memory, invalidation cost and
worst-case latency. Test the first read, repeated reads and every mutation.
Similarly compare a linear scan to a hash or sorted representation at
realistic cardinalities; asymptotic complexity is not measured time.

## 4. Traversal and locality (PERF-012)

For a flat row-major matrix, compare a strided column-first reduction with a
contiguous row-first reduction. Use integer values and a sufficiently wide
accumulator under a proven sum bound to avoid floating-point reassociation
and signed overflow as confounders.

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

Swap the loop nesting for the reference; keep shape checks and arithmetic
identical. For a contiguous row-major array, adjacent columns are adjacent
elements. Measure bandwidth and cache/TLB events; the compiler may flatten
or transform loops, so inspect optimized output. For multi-pass matrix
kernels, investigate blocking based on reuse and cache capacity. A reduction
alone is not proof that tiling will help.

## 5. Bounded arena allocation (PERF-013)

**Problem.** Request-scoped temporary storage with a fixed capacity budget.
Use the standard polymorphic memory resource instead of writing an allocator
before demonstrating a need.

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

Objects are destroyed in reverse declaration order; the vector dies before
the resource and its backing storage. The null upstream resource makes
exhaustion fail with std::bad_alloc rather than silently allocating on the
heap. A production boundary must define the failure behavior. A 64 KiB local
buffer is only acceptable with a verified stack budget. A monotonic resource
does not run destructors of arbitrary objects for the programmer. Do not
call release while live objects or outstanding borrows depend on the resource.

**Experiment.** Compare normal vector growth, one validated reservation,
and arena-backed storage. Track allocation count/bytes, peak retained memory,
latency percentiles and exhaustion behavior. Avoid a benchmark whose compiler
eliminates all unused work.

## 6. Compile-time work and static dispatch (PERF-014/015)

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

The table initialization is constant-evaluated. Runtime indexing still has a
memory cost and requires a valid index; a simple multiply may be faster than
a cache-missing lookup. Measure table size, binary size, build cost and
runtime workload.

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

Static type information permits inlining/specialization but does not
guarantee it. Compare with a virtual interface under identical runtime
behavior. Runtime plug-ins may require dynamic dispatch. Excessive template
instantiation can hurt build time and instruction-cache locality.

## 7. Zero-copy interfaces (PERF-016)

```cpp
#include <cstddef>
#include <span>
#include <string_view>

[[nodiscard]] auto countSeparators(std::string_view input) noexcept
    -> std::size_t
{
    std::size_t count{};
    for (char ch : input) {
        count += (ch == ',');
    }
    return count;
}

[[nodiscard]] auto sum(std::span<const float> values) noexcept -> float
{
    float total{};
    for (float value : values) {
        total += value;
    }
    return total;
}
```

Views borrow rather than own. The backing object must remain live and valid
for the duration of each call. An asynchronous operation must either establish
a longer lifetime or own the data; storing a view into a temporary string is
invalid. Compare with pass-by-value only when the ownership/semantics are
equivalent. A copy may be the correct choice for small objects, isolation,
or a dense representation that improves subsequent processing.

## 8. Vectorization and branch behavior (PERF-018/019)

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

The extent check does not prove non-overlap; a production API must document
or enforce the overlap contract. No compiler-specific no-alias assumption is
introduced. A compiler can emit runtime alias checks and a vectorized loop
with scalar remainder handling. Inspect remarks before adding intrinsics.

```bash
clang++ -std=c++20 -O3 -Rpass=loop-vectorize \
    -Rpass-missed=loop-vectorize -Rpass-analysis=loop-vectorize \
    -c vector_example.cpp
```

Compare an ordinary conditional count to a boolean increment:

```cpp
#include <cstddef>
#include <span>

auto countAbove(std::span<const int> values, int threshold) -> std::size_t
{
    std::size_t count{};
    for (int value : values) {
        count += (value > threshold);
    }
    return count;
}
```

For a side-by-side reference and candidate, see the [complete branch comparison](PERFORMANCE.md#perf-019--microarchitecture). Both may compile to the
same instructions. Use predictable, mixed and random inputs, inspect assembly
and compare branch misses, cycles and throughput. Branchless is a hypothesis,
not a blanket rule. Never speculatively evaluate an expression whose effects
or validity depended on a condition.

## 9. Concurrency, ownership and false sharing (PERF-020/021)

```cpp
#include <atomic>
#include <cstdint>
#include <new>

#if defined(__cpp_lib_hardware_interference_size)
struct alignas(std::hardware_destructive_interference_size) Counter
{
    std::atomic<std::uint64_t> value{0};
};
#else
// Portable fallback: no unsupported cache-line-size assumption.
struct Counter
{
    std::atomic<std::uint64_t> value{0};
};
#endif

void increment(Counter& counter) noexcept
{
    counter.value.fetch_add(1, std::memory_order_relaxed);
}
```

Relaxed ordering is appropriate for an independent statistical counter that
does not publish other data; it is not a replacement for a synchronization
protocol. The fallback remains correct but may exhibit false sharing.
Interference-size constants are implementation-dependent and can affect ABI.
Keep this type internal to a consistent target configuration. Atomic
operations are not necessarily lock-free. If one writer owns each counter
and aggregation occurs after thread join, non-atomic thread-local accumulation
may be a better candidate.

**Experiment.** Compare packed versus separated counters across thread counts
on actual hardware. Test correctness, total counts, scaling, CPU utilization,
coherence traffic when available, and footprint. Do not assume padding or
lock-free algorithms always win.

## 10. Compiler, measurement and reproducibility (PERF-022–PERF-027)

Use optimized builds with matching configuration and recorded flags. The main
[compiler rule](PERFORMANCE.md#perf-022--compiler-and-binary-optimization)
includes the native ISA/ThinLTO example; the [counter rule](PERFORMANCE.md#perf-023--performance-counters)
includes perf record and perf report.
The following commands are examples for a compatible Clang target, not
universal shipping defaults:

```bash
clang++ -std=c++20 -O3 main.cpp -o app-baseline
clang++ -std=c++20 -O3 -flto=thin main.cpp -o app-lto

clang++ -std=c++20 -O3 -fprofile-instr-generate main.cpp -o app-train
LLVM_PROFILE_FILE="app.profraw" ./app-train
llvm-profdata merge app.profraw -o app.profdata
clang++ -std=c++20 -O3 -fprofile-instr-use=app.profdata \
    -flto=thin main.cpp -o app-pgo

# Linux, if the PMU events and permissions are available:
perf stat -r 10 -e cycles,instructions,branches,branch-misses,cache-misses \
    -- ./app-baseline
```

The training invocation must actually exercise representative workloads.
ThinLTO needs compatible linker support; BOLT is optional on supported binary
formats and targets. Compare O2, O3, LTO, PGO, and post-link changes separately
where practical. Never silently enable fast-math, remove security checks,
or raise the minimum ISA of a portable shipping build.

**Microbenchmark example (Google Benchmark, external dependency).**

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

The benchmark measures a repeated warm reduction with allocation outside the
timed loop. It does not measure startup or allocation. The harness barriers
help prevent optimization of the measurement but are not proof of a valid
benchmark. Validate the result separately, inspect optimized code when needed,
compare equivalent candidates and use multiple independent repetitions.
Randomize the execution order when appropriate, control thermal/frequency
and background load, and preserve all sample data.

Run applicable sanitizer builds independently, for example:

```bash
clang++ -std=c++20 -O1 -g -fsanitize=address,undefined \
    -fno-omit-frame-pointer main.cpp -o app-sanitized
```

TSan normally requires a separate build. Sanitizer success is limited
evidence, not proof that undefined behavior is absent.

## 11. Worked quantitative models

### Amdahl

A 100-unit baseline has 90 units of optimizable work and 10 unchanged.
A tenfold local improvement yields 9 + 10 = 19 units, or 100/19 = 5.263×
overall speedup. The absolute ceiling in the fixed-work model is 10×.
Use the observed fraction of end-to-end time, not the fraction of source
lines. See the [diagram](assets/performance/amdahl.svg).

### Roofline

Assume a compatible compute ceiling of 1,000 GFLOP/s and sustained bandwidth
of 100 GB/s. A kernel at 2 FLOP/byte has a modeled ceiling of 200 GFLOP/s;
at 20 FLOP/byte it has 1,000 GFLOP/s. The crossover is 10 FLOP/byte.
A hypothetical observation of 150 GFLOP/s in the first case is 75% of that
modeled ceiling. All numbers here are synthetic; measure actual arithmetic
intensity at a stated memory boundary and use consistent counting of FMA,
precision and core count. See the [diagram](assets/performance/roofline.svg).

### Decision exercise

A proposed SIMD kernel is 2× faster in a microbenchmark but accounts for
only 5% of end-to-end time. Under fixed-work assumptions the expected overall
speedup is 1/(0.95 + 0.05/2), approximately 1.026×. Decide whether extra
complexity is justified by the real latency/throughput budget, target
coverage, maintenance cost and measurement uncertainty. Do not extrapolate
the local 2× claim to the application.

## 12. Engineering acceptance checklist

| Question | Required evidence |
|---|---|
| Is the problem and target defined? | Workload, metric, baseline and target or stated assumption |
| Is the optimization relevant? | Profile or justified algorithmic/resource model |
| Is the candidate correct? | Equivalent outputs, edge cases, failure paths, ownership and numerical contracts |
| Is the improvement real? | Comparable optimized builds, repeated samples and dispersion |
| Are trade-offs acceptable? | Memory, tail latency, portability, build and maintenance costs |
| Is it reproducible? | Revision, commands, flags, toolchain and workload |
| Is further iteration warranted? | Remaining bottleneck, measurable target and bounded stop condition |

For the system-level rules (PERF-028–PERF-035), extend the same method to
network and storage I/O, accelerator transfer and dispatch, joules per unit
of work, cold startup, tail latency, serialization/precision and build
scalability. A kernel-only benchmark cannot justify a whole-system claim.

## Further reading

These are background references for engineering method, not claims that
every local rule is mandated by the books:

- John L. Hennessy and David A. Patterson, *Computer Architecture: A
  Quantitative Approach* — quantitative evaluation, parallelism and memory
  hierarchy.
- Randal E. Bryant and David R. O'Hallaron, *Computer Systems: A Programmer's
  Perspective* — machine-level execution, locality, optimization and system I/O.
- Brendan Gregg, *Systems Performance: Enterprise and the Cloud* — workload
  analysis, observability, latency and bottleneck diagnosis.
- Bjarne Stroustrup, *The C++ Programming Language*, 4th ed. — resource
  management and abstraction; consult current standard/toolchain documentation
  for C++20–26 facilities not covered by that edition.
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/) —
  performance, resource management, concurrency and safety guidance.
- [Agner Fog's optimization manuals](https://www.agner.org/optimize/) —
  processor-specific optimization and measurement.
- [Williams, Waterman and Patterson: Roofline](https://doi.org/10.1145/1498765.1498785)
  — the original performance model.
- [LLVM vectorizer documentation](https://llvm.org/docs/Vectorizers.html)
  and [Google Benchmark user guide](https://google.github.io/benchmark/user_guide.html)
  — tool-specific practice.
