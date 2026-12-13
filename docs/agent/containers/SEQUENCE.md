# Sequence Containers — Storage, Traversal and Mutation

FEAT-026/027, SAFE-014/015, PERF-004/011–013. See
[selection](README.md), [inplace_vector](INPLACE_VECTOR.md), [hive](HIVE.md).

| Container | Access | Growth / insertion | Storage |
|---|---|---|---|
| array | random O(1) | no size change | N live elements inline |
| vector | random O(1) | back amortized O(1), middle O(n) | contiguous dynamic buffer |
| deque | random O(1) | single end insertion O(1), middle linear | noncontiguous |
| list | bidirectional, search O(n) | single insert/erase O(1) given position | nodes |
| forward_list | forward, search O(n) | single insert_after/erase_after O(1) given predecessor | nodes |

Complexities exclude finding positions and may include element operations.
No assumption about node/block sizes or allocator cost.

## std::array<T,N> — fixed live count
Use fixed dimensions, lookup tables, matrix coefficients or protocol fields
with exactly N constructed elements. No separate element-buffer allocation.
Use value initialization (array<int, 4>{}) for scalar zeroing when required.
N==0: never front/back/index; data() need not be null. Move/swap is element
work, not a pointer exchange. Large inline arrays can exceed stack or cache
budgets; storage duration depends on owner. Avoid for variable live counts
of expensive objects or unbounded input; compare inplace_vector and vector.
Test exact extents, initialization, zero extent, copying and ABI constraints.
Do not serialize object representation as a portable wire format.

## std::vector<T> — default owning contiguous sequence
Choose for dense iteration, random access, SIMD-friendly contiguous data,
dynamic input and append-heavy workloads. Reserve once from a validated size
estimate when useful; reuse scratch buffers or use a bounded PMR resource
where justified. reserve() does not construct elements; resize() changes
live size. Repeated reserve(size()+1) can defeat amortized growth; do not
assume a doubling factor. On reallocation, all handles and end become
invalid; without reallocation, append preserves existing element handles
but invalidates end; insertion/erase affects positions at/after mutation.
Account for move/copy exception guarantees and allocator propagation.
Avoid for frequent middle erases with stable handles or hard no-allocation
requirements unless a verified preallocation contract suffices. Test
reserve/resize, capacity crossings, erase result, moved-from valid state.
Measure new, reserved and reused buffers, traversal, relocation and peak
memory; do not infer vector<bool> contiguity (see views guide).

## std::deque<T> — indexed, two-ended growth
Use queues with front/back operations plus indexed access, where contiguous
storage is not required. Typical segmented storage avoids relocating all
live elements on end growth, but adds indirection and may allocate blocks.
End insertion invalidates iterators, not references to existing elements.
Middle insertion invalidates both; erase has position-specific guarantees
(including past-the-end). Do not cache iterators or use deque as a span.
Do not claim no allocation or fixed worst-case latency from O(1).
For pure FIFO use queue; for bounded real-time FIFO consider a verified
ring buffer. Compare vector for scan-heavy data and list for stable-node
operations. Test both ends, empty checks, index semantics, safe references.

## std::list<T> — bidirectional nodes, stable surviving handles
Choose when known-position insertion/erase or node transfer/splice dominates,
bidirectional order matters and surviving references must remain valid.
No random access; finding an insertion position costs traversal.
Node overhead, allocator pressure and pointer chasing may dominate O(1)
mutation. Erase invalidates only erased elements; splice preserves moved
element handles but they belong to destination. Check allocator equality
and exact splice preconditions; whole-list and single-node splice are
constant complexity, cross-list range splice may be linear. Use member sort
and merge with sorted input/comparator requirements. Avoid using list merely
because middle insert is O(1); compare dense vector and hive. Test membership,
order, survivor addresses, splice and destruction without using erased handles.

## std::forward_list<T> — forward-only nodes
Use when stable singly linked nodes and predecessor-based mutation genuinely
match traversal; it has no size() and no back()/reverse iteration. Avoid
repeated distance() in loops; maintain a count only with an invariant if
needed. before_begin() is a predecessor sentinel, never dereference it.
Use insert_after/erase_after and splice_after with valid predecessor and
allocator requirements. Erase destroys only removed nodes. Transfer cost
depends on overload and range traversal; do not assume all splice O(1).
Compare list if backward traversal or constant size is needed, and vector
for dense scans. Test predecessor handling, empty list, transfer and order.

Sources: https://en.cppreference.com/cpp/container and
https://eel.is/c++draft/sequences. See per-operation contracts, not just
a generic invalidation table.
