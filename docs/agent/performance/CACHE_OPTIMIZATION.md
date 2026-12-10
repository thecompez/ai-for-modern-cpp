# Cache And Memory Optimization

PERF-038–040, PERF-020/021/026. Wider vectors cannot remove the memory
bandwidth ceiling. Estimate useful bytes per element and compare actual
memory traffic (including write allocate, cache misses and extra passes).
Measure working-set transitions across cache levels, locality, access
stride, alignment, page/TLB pressure and NUMA placement. Cache-line sizes
and bandwidth vary by hardware; never assume a universal 64-byte line.

Batch/tile only when measured reuse benefits. Avoid false sharing among
writers, unnecessary gather/scatter, excessive prefetch and extra copies.
Non-temporal stores and explicit prefetch require target-specific evidence,
ordering/visibility correctness and comparison against ordinary accesses.
Prefer default element alignment in standard SIMD; stronger alignment
must hold at each subspan offset, not just allocation base. Misalignment
relative to SIMD width is valid under ordinary element alignment.
Record throughput/latency, memory traffic and end-to-end cost; tune layout,
not just instructions. See PERF-026 for bandwidth/compute ceilings.
