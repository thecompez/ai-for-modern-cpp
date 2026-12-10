# C++26 SIMD Engineering

Apply PERF-036–040 alongside PERF-018, FEAT-004, FEAT-017 and SAFE.
Reference: https://cppreference.com/cpp/numeric/simd (C++26 draft library).
Data-parallel lanes operate on independent values; width does not guarantee
speedup, single-cycle execution, or runtime ISA dispatch.

## API selection

Use the current namespace std::simd in <simd>. Earlier Parallelism TS
std::experimental::simd/native_simd, where expressions and copy_from/copy_to
are not the current API. Never invent a standard feature macro. Separate
compiler language mode, library availability, compile/link probes, and
runtime correctness. __cpp_lib_simd >= 202411L is the baseline advertised
feature; individual later operations may require their own probe. C++29
bit operations such as simd shl/shr must not be labeled C++26.

| API family | Use and contract |
|---|---|
| vec<T>, vec<T,N>, basic_vec | Native or explicit lane count, implementation-dependent ABI; size() not bytes |
| mask, basic_mask, comparisons | Per-lane predicates; use mask type compatible with the vector |
| select, min, max, minmax, clamp | Element-wise selection; don't assume masked-off arithmetic is never evaluated |
| unchecked_load/store | Contiguous ranges with at least the required number of live elements; obey flags |
| partial_load/store | Short range, zero-fill inactive loaded lanes, write only existing elements; separately probe/test |
| alignment, alignment_v, flags | Use default element alignment unless stronger alignment is proved for each offset |
| all_of, any_of, none_of, reduce_count | Convert lane predicates to scalar facts/counts |
| reduce, reduce_min/max, reduce_min/max_index | Horizontal operations; identity, valid lanes, order and numeric stability |
| rebind, resize, chunk, cat, iota | Type/width conversion and composition; validate conversions, lane mapping and costs |
| permute, compress, expand | Reordering and compaction; probe exact supported overload, bounds and inactive lane semantics |
| unchecked/partial gather and scatter | Validate indices, live ranges, write conflicts and mask semantics; never presume contiguous access |
| vector math and classification | Check domain, NaN, infinities, signed zero, rounding and exception semantics; separate feature probes |

Reference API documentation:
[load](https://cppreference.com/cpp/numeric/simd/load),
[store](https://cppreference.com/cpp/numeric/simd/store),
[select](https://cppreference.com/cpp/numeric/simd/select),
[reduce](https://cppreference.com/cpp/numeric/simd/reduce),
[alignment](https://cppreference.com/cpp/numeric/simd/alignment).
Do not infer complete library support from these references or the compiler version.

## Reference kernel

The fixture implements modulo-2^32 addition on equal-length uint32_t spans.
The destination must be disjoint from each input or exactly alias it;
partial overlap is explicitly excluded. Validate sizes before indexing.
No extra alignment assumption, no out-of-range pointer formation.

```cpp
using V = std::simd::vec<std::uint32_t>;
constexpr auto width = static_cast<std::size_t>(V::size());

std::size_t i{};
for (; dst.size() - i >= width; i += width) {
    const auto lhs = std::simd::unchecked_load<V>(a.subspan(i, width));
    const auto rhs = std::simd::unchecked_load<V>(b.subspan(i, width));
    std::simd::unchecked_store(lhs + rhs, dst.subspan(i, width));
}

for (; i < dst.size(); ++i) {
    dst[i] = a[i] + b[i];
}
```

This deliberately uses a scalar tail. A partial load/store replacement is
allowed only when that exact overload is verified, including every tail
length and canaries. Masked selection is not a general substitute for safe
division or safe memory accesses; ensure every evaluated lane is valid.
Do not permit signed overflow, invalid shifts, narrowing, or arithmetic
reassociation that violates the domain. Financial, cryptographic and
reproducible numerical algorithms require their own correctness contracts.

## Feature and runtime gates

The fixture's CMake probes require actual block load/store/add compilation
and the standard macro before enabling the standard path. The preview
option is explicit and reference-only, not production approval. Partial
load/store and mask/select/reduce are probed independently with runtime
oracles before optional CTest registration; an unverified family is
reported as such. The required-standard option also fails if these tested
families are unavailable. Always test the forced fallback separately.
Cross compilation requires an actual target run (no host inference).
Use a fresh build directory when compiler/STL/ISA flags, runtime loader or
probe inputs change. Do not reuse stale cached CMake probe results.

Read [VECTORIZATION](VECTORIZATION.md), [CPU_DISPATCH](CPU_DISPATCH.md),
[DATA_LAYOUT](DATA_LAYOUT.md), [CACHE_OPTIMIZATION](CACHE_OPTIMIZATION.md)
and [the executable fixture](../../../tests/fixtures/simd/README.md).
