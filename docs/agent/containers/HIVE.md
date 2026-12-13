# C++26 Hive — Stable Element Storage

Apply FEAT-018, FEAT-026, PERF-004/011/025/027, SAFE and MDL.
Start with [Container Engineering](README.md) and compare other applicable
families. Sources:
https://cppreference.com/cpp/container/hive
https://wg21.link/P0447R28
https://eel.is/c++draft/hive

## Select for semantics, not novelty

std::hive<T, Allocator> and std::pmr::hive<T> use multiple element
blocks and reuse erased slots. Good candidates are churn-heavy sets
of live objects where traversal and surviving-element address stability
matter and insertion order is not a requirement. Single emplace is
constant complexity; erasure also accounts for empty-block management,
which can cost linear time in the number of blocks in the worst case.
Neither contiguous memory nor random-access indexing is guaranteed.
Bidirectional traversal, unspecified insertion position and block reuse
are part of the contract. Do not assume implementation layout or growth.

| Representation | Select when |
|---|---|
| vector | Contiguous traversal, positional access, compact storage |
| inplace_vector | Fixed bounded capacity, contiguous inline storage |
| deque | Indexed access with end growth; operation-specific invalidation |
| list | Ordered node insertion/splice and stable surviving references |
| hive | Unordered-position churn and stable surviving elements |
| Slot map / generation handles | Logical identity across destruction/reuse, indexed handles |

Measure realistic allocation, occupancy, churn, traversal, memory footprint,
element size, allocator behavior and latency versus alternatives. Hive is
not automatically faster than vector/list and not inherently thread-safe.
A stable pointer is not an owning pointer or a durable identity.

## Invalidation and ownership

- Single emplace/insert preserves existing element references, pointers
  and iterators but invalidates cached end(). Insertion may fill an old hole.
- Erase destroys its target and invalidates that element's references,
  pointers and iterators. Erasing the last element in traversal can also
  invalidate end(). Never dereference an erased iterator, even if its slot
  is reused. Use erase's returned iterator and reacquire end().
- reserve and trim_capacity preserve live references, pointers, iterators
  and end(). trim_capacity frees reserved blocks; it does not promise that
  active holes are compacted.
- shrink_to_fit is nonbinding and may relocate all elements. reshape can
  reallocate elements and invalidate all handles. sort may invalidate
  pointers/references/iterators and is not necessarily stable.
- splice transfers live elements with their addresses intact; require
  allocator equality, distinct containers and compatible block limits.
  Moved iterators now belong to the destination. Refresh end() on both.
  Splice can allocate/throw and is not universally constant time.
- clear, assignment, destruction, allocator-sensitive move/swap and
  PMR resource lifetime must follow their exact contracts. Do not infer
  thread safety from stable addresses.
- get_iterator(p) requires a pointer to a currently live member, not a
  validation of arbitrary/stale pointers; complexity is linear in active
  blocks. Use explicit logical IDs/generations for externally retained
  handles. unique removes consecutive equivalent values, not all duplicates.

Use hive_limits, block_capacity_limits/default_limits/hard_limits,
is_within_hard_limits and reshape only after checking hard constraints
and measuring tradeoffs. Capacity does not equal live size; reserve is
not compaction. Avoid exposed backend types across public ABI or wire formats.

## Example (native standard path)

```cpp
#include <hive>
#include <memory>

std::hive<int> values;
const auto kept = values.emplace(10);
const auto removed = values.emplace(20);
const auto* address = std::addressof(*kept);
values.erase(removed);
values.emplace(30);
// address remains valid for the surviving element; ordering is unspecified.
```

Check __cpp_lib_hive >= 202502L and compile/link the exact operations;
verify runtime behavior before adoption. The fixture uses noncopyable,
nonmovable records and tests survivor addresses, destruction, membership,
and (native only) reserve/trim/get_iterator. std::list is a portable fallback
for this deliberately restricted unordered-membership contract, not a
drop-in substitute for hive capacity/ordering/complexity APIs. Do not
advertise a native test when only fallback ran.
