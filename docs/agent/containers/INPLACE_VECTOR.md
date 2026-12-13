# C++26 Inplace Vector — Fixed-Capacity Engineering

FEAT-028, FEAT-001/002/004, SAFE-014/015, PERF-004/011–013/025/027.

## When to choose
Use std::inplace_vector<T,N> when live count varies, a small maximum N is
provable by domain/protocol/architecture, inline storage is affordable, and
eliminating element-buffer allocation/reallocation is valuable. Examples:
bounded render batches, protocol metadata, small temporary collections,
bounded audio events or accounting dimensions. A batch limit must have a
defined flush/reject/split policy, not silently discard input. Prefer array
for exactly N live values; vector for unbounded or sparse-large capacities;
reserved/reused vector or bounded PMR for runtime-selected capacity.
Do not mechanically replace vector or invent a bound from an average.

## Why it can be fast
The elements occupy storage within the owning object; append within capacity
does not allocate or relocate existing elements. Contiguous traversal,
potentially fewer indirections and allocator interactions, and fixed
compile-time capacity can help optimization and tail latency. Both vector
and inplace_vector are contiguous, so traversal alone need not improve.
The element type can allocate, throw, block or perform expensive construction.
Inline is not synonymous with stack. Moving the owner may move elements.
Do not claim allocation-free application or hard real-time behavior.

Memory budget: N*sizeof(T) is the element storage requirement, not exact
sizeof(container) (metadata, alignment and padding matter; N==0 special).
For N=1024 and 128-byte elements, 10,000 owners reserve about 1.22 GiB
of element storage even if empty. Measure occupancy, owner count and actual
sizeof, including hot/cold layout. Copy/move/swap can be linear in live
elements, unlike common constant-time vector move/swap. Middle insert/erase
can shift elements. Prefer compact owners if capacity dominates cache.

## Correctness and failure policy
Default construction creates zero live elements, including N==0. Never
index capacity or form span(data(), capacity()). reserve(n) cannot grow
capacity; exceeding N throws bad_alloc; shrink_to_fit cannot reduce N.
Ordinary push_back/emplace_back at full capacity throw std::bad_alloc
despite no allocation of a new buffer. Treat capacity exhaustion as a
domain outcome rather than an out-of-memory diagnosis where appropriate.
try_push_back/try_emplace_back report no room without inserting or moving
from the input on the full path; element construction can still throw.
Use bool(result) and *result for both supported pointer/optional-reference
revisions; do not expose preview signatures at public ABI boundaries.
unchecked_push_back/unchecked_emplace_back require proven spare capacity;
never call at full capacity, never test actual UB. Prefer checked/try
operations unless measured evidence and a local proof justify unchecked.
For bulk insertion, validate count using N-size() (avoid addition overflow);
single-pass input may need bounded staging or explicit partial-progress
semantics. Do not assume every range operation has a strong guarantee.
Reacquire end after append. Existing element references survive successful
end insertion; middle mutation invalidates at/after affected position.
Move/swap/assignment/clear need operation-specific lifetime and handle
review; do not transfer vector pointer-stability assumptions. No concurrent
mutation without synchronization.

## Safe bounded admission
```cpp
#include <inplace_vector>

auto tryAdd(std::inplace_vector<int, 8>& pending, int value) -> bool
{
    return static_cast<bool>(pending.try_push_back(value));
}
```

When a full check is performed before unchecked insertion, the same owner
must remain exclusively controlled until insertion. For nontrivial elements
test constructor/destructor counts, exception paths and full admission
without consuming the argument; test zero capacity and actual live extent.

## Feature revisions and measurement
Check <inplace_vector> and __cpp_lib_inplace_vector plus the exact required
API: 202406L is the earlier revision, 202603L changes try return types to
optional<reference>. P4022R0 removes try_append_range from C++26; do not
depend on it even when an older library exposes it. Feature-probe constexpr
and nontrivial types independently when needed. Never fake a standard type
or feature macro. Use a separately tested bounded vector adapter only if
allocation/ABI differences are permitted; otherwise fail the required
capability. Test actual native APIs separately from fallback.

Compare fresh vector, vector with reserve, reused reserved vector,
inplace_vector and proved unchecked insertion; compare array with explicit
live count only if equivalent object lifetime semantics are possible.
Vary size/occupancy, element type, churn, copy/move and owner count. Report
allocation counts, sizeof, throughput and latency distributions; measure
in optimized builds with observable checksums, repeat samples, no timing
assertions in unit tests. Do not infer native speed from a fallback run.

Sources: https://en.cppreference.com/cpp/container/inplace_vector
https://wg21.link/P0843R14 ; https://wg21.link/P3981R2 ;
https://wg21.link/P4022R0 ; https://eel.is/c++draft/inplace.vector.
