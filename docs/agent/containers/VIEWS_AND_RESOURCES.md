# Views, Specialized Storage and Allocator Resources

FEAT-032/033, FEAT-022/023, SAFE-014/015, PERF-004/013. A borrowed view is
not an owning container. Allocation policy is not a lifetime policy.

## std::span<T, Extent> — borrowed contiguous sequence
Use to express a function's contiguous borrowed range rather than coupling
it to vector/array/inplace_vector. Dynamic extent accepts varying live
size; static extent encodes a required dimension, not ownership.
Construct from valid live elements, not capacity or a dangling temporary.
Avoid storing beyond source lifetime, across reallocation/erase or
asynchronous suspension without a proven owner. subspan requires valid
offset/count, check with count <= size-offset after offset validation.
operator[] has preconditions; at is C++26 and needs a probe. Const span
object does not imply const elements: use span<const T> for read-only.
Test empty, fixed extent, subviews, boundary arithmetic and owner mutation
policy; never dereference invalid views.

## std::mdspan — borrowed multidimensional mapping (C++23)
Use multidimensional extents, row/column-major or explicit strided mapping
without owning allocation. layout_right and layout_left map dimensions
differently; layout_stride is not necessarily dense. Verify mapping,
required_span_size, checked extent arithmetic, alignment, underlying
storage size and accessor semantics. Do not assume uniqueness, exhaustive
mapping or contiguity for arbitrary layouts/accessors. Use owning
vector/array or domain buffer for lifetime; retain owner across async work.
Probe __cpp_lib_mdspan and exact indexing/mapping API. Test non-square
shapes, stride/padding, zero extents and boundary mapping with a known
oracle. See [advanced engineering](../ADVANCED_ENGINEERING.md) for numerical workload decisions.

## std::vector<bool> and std::bitset<N>
vector<bool> is a specialized dynamic bit sequence: proxy references,
no guarantee of contiguous bool objects, no span<bool> construction.
Do not assume taking bool& or independent concurrent writes to distinct
bits is safe. Choose for measured compact bit storage; compare byte flags
for regular addressing, SIMD or independent writes. bitset<N> provides
fixed logical bit count and bitwise operations, not a normal iterable
container. Check indexed preconditions, use test for checked access;
to_ulong/to_ullong can overflow. Avoid assuming raw representation or
portable serialization. Test bit boundaries, all-zero/all-one, shifts,
proxy behavior and conversion limits.

## std::basic_string and std::basic_string_view
String owns contiguous characters with size distinct from capacity; a
terminator exists at data()[size()] but embedded NUL is possible. Do not
assume small-string optimization, a particular encoding or that character
count equals user-visible glyph count. Reserve only where justified;
review invalidation for exact non-const operation. string_view borrows
characters and need not be NUL-terminated; don't pass its data() alone
to a C string API. Never retain a view into a temporary or mutated owner.
Use owning string for durable/async text, view for bounded synchronous
parsing. Test empty, embedded NUL, substring and encoding boundaries.
Use appropriate byte/text contracts; not every contiguous byte buffer is text.

## std::pmr and allocator-aware containers
Prefer ordinary allocation unless allocation profile/budget/lifetime
justifies PMR. Applicable aliases include pmr::vector, deque, list,
forward_list, map/multimap, set/multiset, unordered_* and string; C++26
pmr::hive is feature-gated. Flat adaptors can use allocator-aware
underlying sequences subject to their constructors/contracts.
array/inplace_vector have no allocator for their inline element buffer.
monotonic_buffer_resource fits bulk lifetimes; individual deallocation
does not reclaim space. Its default upstream can allocate: for a hard
budget use explicit backing storage and null_memory_resource upstream,
handle bad_alloc and measure alignment/overhead. Pool resources fit
repeated allocations; unsynchronized_pool_resource requires exclusive
access, synchronized_pool_resource does not make containers thread-safe.
Resources must outlive all users; destroy containers before release().
Check allocator equality/propagation for copy/move/swap/splice; unequal
nonpropagating allocator swap can violate preconditions. Do not assume
copy/move preserves resource or is constant complexity. Prefer explicit
resource selection at architectural boundaries. Test exhaustion, upstream
counts, resource lifetime, and cross-resource transfers permitted by API.

## Other adjacent storage
Use optional for zero/one owned value, variant for a closed sum type,
valarray only for justified numeric semantics, and custom ring/slot maps
only when standard containers cannot express bounds or identity contracts.
Do not use raw storage as constructed T objects. Qt containers must follow
the actual Qt version's implicit sharing/detach/invalidation, thread and
ABI semantics; never infer equivalence with similarly named STL types.

Sources: https://en.cppreference.com/cpp/container ;
https://en.cppreference.com/cpp/memory/memory_resource ;
https://eel.is/c++draft/views.
