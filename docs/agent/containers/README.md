# Container Engineering — Decision Entry Point

Apply FEAT-002, FEAT-004, FEAT-026–033, SAFE-014/015 and PERF-004/011–013/027.
Select by contract first, workload second, measured evidence third; do not
replace containers mechanically. This directory covers every standard container
family, adaptors, non-owning array views, allocator-aware variants and adjacent
specialized storage. Check the exact standard/library version and operation.

| Requirement | Candidate | Required follow-up |
|---|---|---|
| Fixed live element count, contiguous | std::array | [Sequence](SEQUENCE.md) |
| Variable count, dynamic contiguous capacity | std::vector | [Sequence](SEQUENCE.md) |
| Variable count, proven small fixed maximum, inline storage | std::inplace_vector | [Inplace vector](INPLACE_VECTOR.md) |
| Frequent growth at both ends, random access | std::deque | [Sequence](SEQUENCE.md) |
| Stable live addresses, arbitrary insertion position, churn | std::hive | [Hive](HIVE.md) |
| Stable nodes, ordered splice | std::list / std::forward_list | [Sequence](SEQUENCE.md) |
| Ordered search, range queries, stable nodes | std::map / multimap / set / multiset | [Associative](ASSOCIATIVE.md) |
| Equality lookup, no sorted iteration requirement | std::unordered_map / unordered_multimap / unordered_set / unordered_multiset | [Associative](ASSOCIATIVE.md) |
| Read-heavy ordered compact storage, bulk builds | std::flat_map / flat_multimap / flat_set / flat_multiset | [Associative](ASSOCIATIVE.md) |
| LIFO / FIFO / priority extraction only | std::stack / queue / priority_queue | [Adaptors](ADAPTORS.md) |
| Borrowed contiguous data or multidimensional mapping | std::span / mdspan | [Views and resources](VIEWS_AND_RESOURCES.md) |
| Packed bits or text ownership/borrowing | std::vector<bool> / bitset / basic_string / basic_string_view | [Views and resources](VIEWS_AND_RESOURCES.md) |
| Allocation locality, budgets, arena or pool | std::pmr::* / allocator-aware containers | [Views and resources](VIEWS_AND_RESOURCES.md) |

## Required decision record

For a material container decision, document: ownership and lifetime; element
size/alignment and move/copy/destruction cost; live count and occupancy
distribution (not just maximum); hard bound and source of proof; traversal,
lookup, insertion/erase distribution; order, duplicates and key equivalence;
handle stability; allocation, peak memory and latency budgets; concurrency,
failure policy, allocator/resource lifetime and public ABI. Compare at least
the realistic baseline and candidate for performance-sensitive changes.
A small bounded working set may merit inplace_vector, but a mostly empty
large inline capacity may harm cache density. A known count may favor array.
Do not infer stack placement from inline storage. Do not assume a hash table
beats contiguous linear search at small sizes.

## Selection and verification

- Prefer the least restrictive abstraction at interfaces (e.g. span for
  borrowed contiguous data); preserve required lifetime and extent.
- Preserve semantic order, duplicates, comparator/hash equivalence, iterator
  stability and error behavior when migrating. No implicit truncation.
- Distinguish amortized, average and worst-case complexity. Include element
  work, allocator overhead and working-set costs. Neither complexity nor a
  microbenchmark alone proves end-to-end speed or real-time behavior.
- Probe macro and exact operations for new C++23/26 APIs. Unsupported native
  APIs are NOT VERIFIED; a fallback is a separately tested limited contract.
- Test empty, boundary, full, failure, invalidation (without using invalid
  handles), move/copy, resource lifetime and domain invariants where relevant.
- Benchmark equivalent semantics with actual size/churn distributions,
  optimized build, consumed results, repeat samples, allocation count,
  memory footprint and tail latency where meaningful. Include reserved and
  reused vector, not only a deliberately inefficient baseline.

Read only the relevant family guides in full, plus canonical safety,
performance and API policies. Sources: https://en.cppreference.com/cpp/container
and https://eel.is/c++draft/containers. Use the target's current standard
and library documentation for operation-specific exceptions.
