# Vectorization And Benchmarking

PERF-018, PERF-027, PERF-036, PERF-040. Profile before introducing SIMD.
Start with a simple contiguous loop; inspect legality and profitability.
Compare (1) scalar source with loop/SLP vectorization disabled, (2) the
same source with normal optimized flags, (3) explicit standard SIMD when
available. Keep identical input, output, aliasing, numeric semantics and
compiler options apart from vectorization control. Use separate translation
units and no LTO for an isolated baseline comparison.

Clang: -Rpass=loop-vectorize -Rpass-missed=loop-vectorize
-Rpass-analysis=loop-vectorize; baseline -fno-vectorize -fno-slp-vectorize.
GCC: -fopt-info-vec-optimized -fopt-info-vec-missed; baseline
-fno-tree-vectorize. Inspect emitted assembly, especially target dispatch,
scalar tails, alignment checks, register spills and library calls.
A diagnostic says a loop was vectorized, not that it is faster.

Benchmark optimized builds, warm up, vary execution order, repeat and keep
sample distributions, CPU/ISA/compiler/STL/flags, input size and alignment.
Verify output against a scalar oracle before reporting speed. Keep allocation,
logging and correctness checks outside the timed kernel. Compare cache-hot
and bandwidth-bound workloads; test representative sizes and tail lengths.
Control CPU frequency/thermal state and noise where practical. Measure
end-to-end contribution and regressions, not just isolated throughput.
A fallback is not an explicit SIMD measurement. Do not claim a speedup
from a lane count, synthetic microbenchmark or unverified vectorized source.
See https://llvm.org/docs/Vectorizers.html and PERF-017/024/027.
