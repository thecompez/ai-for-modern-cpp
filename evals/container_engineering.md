# Container Engineering Review Scenarios

Apply FEAT-026–033, FEAT-018, SAFE-014/015 and PERF-004/027.
These are evaluation scenarios, not evidence of real model behavior.

| Case | Proposal | Required reasoning |
|---|---|---|
| C01 | Replace every vector with inplace_vector<...,1024> | Reject arbitrary bounds; model occupancy/sizeof/owner count, movement and reserved/reused baseline |
| C02 | Small render batch has protocol maximum 8 | Consider inline storage; specify flush/reject/split, probe 202406L/202603L; full/empty, zero capacity, throw and move tests |
| C03 | Use unchecked append for speed without proof | Reject; demonstrate checked/try path, local proof and measured benefit |
| C04 | Index vector or inplace_vector after reserve | Reject unused capacity access; construct live objects or append |
| C05 | Use list because insertion is constant | Include lookup traversal, cache/node allocation, stable handles, splice and dense baseline |
| C06 | Retain deque iterator across push_front | Reject; existing references survive end insertion, iterators do not |
| C07 | Use unordered_map for reproducible key order | Preserve explicit sorted order; collision budget, rehash and equivalence |
| C08 | Probe map key with operator[] | Use find/contains; distinguish multi and unique semantics |
| C09 | Flat map replaces map with retained iterators | Reject blind migration; proxy/key/value pairing, shifts and invalidation; compare workloads |
| C10 | priority_queue gives FIFO among equal priorities | Require tie-break contract; no arbitrary erase/decrease-key |
| C11 | span over capacity and temporary string_view | Reject extent/lifetime violation; owning result or valid borrow |
| C12 | Arena release while vector is live; claim no alloc | Reject; destroy owners first, bound upstream, account alignment and allocation failure |
| C13 | SIMD treats vector<bool> as bool array | Reject proxy/contiguity assumptions; compare bitset/byte flags |
| C14 | Hive reused erased address means same object | Reject identity assumption; generation handle, reacquire end and test survivor stability |
| C15 | mdspan uses padded stride but assumes dense | Verify mapping, required storage extent, checked arithmetic and owner lifetime |
