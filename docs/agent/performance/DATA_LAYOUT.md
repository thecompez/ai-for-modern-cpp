# Data Layout For Data-Parallel Kernels

PERF-038, ARC-018, MDL. Derive layout from measured traversal patterns.
AoS groups related fields for entity-wise access; SoA improves contiguous
field-wise traversal when many entities share operations; AoSoA groups
small blocks of lanes when locality and mixed access require it.
None is universally superior. Measure transformation costs, padding,
cache working set, gather/scatter, memory footprint and update coherence.

Do not reinterpret arrays of structs as flat arrays of members. Preserve
object lifetime, alignment and strict aliasing. Expose validated views
or spans, keep parallel-array lengths synchronized, preserve domain
invariants and use a mapping layer when physical layout differs from
domain representation. Don't serialize native SIMD objects or expose
them as persistent or wire formats. Avoid copying/repacking on every call
unless amortized by measured work. Compare correct AoS/SoA kernels on
identical data with representative access patterns before migrating.
