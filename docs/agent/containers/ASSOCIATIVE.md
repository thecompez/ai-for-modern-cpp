# Associative Containers — Ordered, Hashed and Flat

FEAT-029/030, SAFE-015, PERF-004/011–013/027. Choose ordering, uniqueness,
equivalence, range operations and reference stability before speed.

| Family | Lookup | Insert/erase | Typical storage |
|---|---|---|---|
| map/set (multi variants) | logarithmic | logarithmic by key (overload-specific) | nodes |
| unordered_map/set (multi variants) | average constant, worst linear | average constant, worst linear for single element | buckets/nodes |
| flat_map/set (multi variants) | logarithmic | linear for default sequence storage, plus search | sorted sequences |

Account for comparison/hash cost, duplicates, allocator cost and output
size; erasing all equivalent keys also depends on count. Hint, range and
iterator overloads have their own complexities.

## Ordered associative: map, multimap, set, multiset
Use map for unique key->value with ordered traversal, lower_bound/upper_bound,
range scans or deterministic key order. set is keys only; multimap and
multiset preserve equivalent-key multiplicity, not a unique mapping.
Keys must obey strict weak ordering; equivalence is !comp(a,b)&&!comp(b,a),
not necessarily operator==. Do not mutate keys through aliases. Insertion
preserves existing handles; erase invalidates only erased elements.
Use find/contains for lookup, at for required mapped access, try_emplace for
conditional creation, insert_or_assign for deliberate replacement.
map::operator[] inserts a default mapped value on absence: never use
as a read-only probe. try_emplace avoids constructing/moving mapped value
inside insertion on an existing key, not evaluation of argument expressions.
Multi variants have no operator[] or at; use equal_range for all matches.
Node extraction/merge requires exact allocator and ownership contracts.
Transparent comparators can avoid temporary key allocation where supported.
Avoid node overhead for compact read-heavy tables; compare flat alternatives.
Test duplicates, ordering, ranges, missing keys, comparator equivalence,
stable surviving addresses and node transfer when used.

## Unordered associative: unordered_map, unordered_multimap,
## unordered_set, unordered_multiset
Use equality lookup where sorted order/range queries are unnecessary.
Hash and equality must agree for equivalent keys; never change key state
that affects them. Multi variants retain multiplicity; use equal_range.
Average constant lookup is not a worst-case guarantee. Poor hash quality,
collisions, load factor, rehash and key construction can dominate. Never
depend on iteration order for serialization, deterministic reports or
signatures; explicitly sort when required. Reserve expected count and
choose max_load_factor before bulk insertion if measured useful.
Rehash/reserve invalidates iterators, not references/pointers to live
elements; insert may rehash; erase invalidates erased elements. Reacquire
iterators after mutation. operator[] mutates unordered_map too.
For untrusted keys, assess adversarial collision cost and size/time budgets;
no blanket assumption std::hash is collision-resistant. Use an approved
bounded/worst-case design if needed. Test forced rehash, retained live
reference, collisions with a deterministic test hasher, duplicates and
hash/equality consistency. Compare sorted vector/flat and tree, include
hit/miss ratio, key length, hash/comparison cost, load and memory.

## C++23 flat_map, flat_multimap, flat_set, flat_multiset
Use compact ordered read-heavy lookup, small/medium lookup tables and
bulk-sorted construction where frequent middle updates and node stability
are not required. Default vector-backed storage improves scan locality
and avoids per-node allocation; flat_map stores keys and mapped values in
separate sequences, not a contiguous array of pair<K,V>. Iterators may
yield proxy references; do not take addresses or assume value_type&.
Lookup logarithmic; inserting/erasing shifts elements (linear for default
storage). Invalidation follows adaptor/underlying-container operation
requirements; default vector reallocation and shifts can invalidate handles.
Conservative rule: reacquire all iterators/references after mutation unless
the exact guarantee is established. No tree-style stable-node assumption.
Map unique vs multimap equivalent keys, set keys vs multiset multiplicity;
respect strict weak ordering and key/value association. Use bulk
construction and sorted_unique/sorted_equivalent only when sortedness and
uniqueness/multiplicity preconditions are actually proved. Never use tags
to skip validation of untrusted input. For custom underlying containers
verify supported random-access sequence, exception and allocator contracts.
Map operator[] can insert; do not use for membership tests.
Probe __cpp_lib_flat_map and __cpp_lib_flat_set (202207L) and exact operations;
test order, equal_range, unique/multi behavior, missing keys and mapping.
Compare tree, hash and sorted vector with equivalent semantics; measure
build cost separately from steady lookup and update/memory footprint.
Fallback to a reviewed tree or sorted sequence only with explicit order,
invalidation, complexity and ABI changes. Do not claim native flat tests
from fallback.

Sources: https://en.cppreference.com/cpp/container ;
https://eel.is/c++draft/associative.reqmts ;
https://eel.is/c++draft/unord.req ;
https://eel.is/c++draft/container.adaptors.
