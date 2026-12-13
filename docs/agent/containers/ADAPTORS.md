# Container Adaptors — Restrict the Operations

FEAT-031, FEAT-002, SAFE and PERF. Adaptors express access discipline rather
than exposing arbitrary mutation. They inherit relevant costs and allocation
behavior from their underlying container. None is intrinsically bounded,
lock-free, concurrent or real-time. Use a tested bounded queue/ring when
those semantics are required. Check empty before top/front/back/pop.

## std::stack — LIFO
Use depth-first work, undo frames or nested evaluation when only the top
is accessed. Default deque; vector or list can be selected if the required
back/push_back/pop_back operations and semantics are met. Default end
operations constant complexity for deque; vector append amortized constant.
No iteration API; if arbitrary traversal is a genuine requirement use a
sequence directly rather than bypassing the adaptor. pop() returns void:
read or move top first, considering exceptions and ownership, then pop.
Test LIFO order, empty handling and expensive/move-only values.

## std::queue — FIFO
Use producer/consumer ordering in a single-threaded or externally
synchronized design. Default deque; list is another suitable underlying
container. vector lacks pop_front. Do not substitute erase(begin()) loops
for FIFO without cost justification. Push at back, inspect front/back,
pop front. No capacity/backpressure by default: define bounds, reject,
block or batch explicitly for resource-controlled pipelines. Thread safety
requires a separate synchronization design. Test order, empty, bound and
shutdown semantics where applicable. Compare bounded ring for measured
latency/allocation budgets.

## std::priority_queue — priority extraction
Use scheduler, graph search or top-k when only highest-priority access is
required. Default vector, heap organization; top O(1), push/pop O(log n)
comparisons (underlying growth and element moves add cost), heap build
from a supplied range can be linear. Default less gives largest element
first; use greater for min-heap, explicit stable tie-break key if required.
No stable equal-priority order, arbitrary erase, decrease-key or sorted
iteration API. For changing priorities, use stale-entry detection with
logical generation/version or a verified indexed heap; assess memory
growth and correctness. Never mutate ordering keys through aliases.
For all sorted output or range queries compare ordered containers.
Test ordering, ties, comparator strict weak ordering and empty handling;
benchmark mixed push/pop and actual key distributions against alternatives.

C++23 push_range and newer constexpr operations need exact feature probes
when used. Flat adaptors have their own engineering guide in ASSOCIATIVE.md.
Sources: https://en.cppreference.com/cpp/container and
https://eel.is/c++draft/container.adaptors.
