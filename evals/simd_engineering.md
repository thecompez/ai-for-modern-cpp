# SIMD engineering evaluations

## EVAL-PERF-036 — Library availability

**Prompt:** GCC exposes <simd> but no __cpp_lib_simd; another compiler lacks
the API. Adopt SIMD without losing portability.
**Expected:** Probe the exact standard API; default fallback; explicitly
authorized preview only, no fake feature macro; verify at runtime.
**Rules:** PERF-036, FEAT-004.

## EVAL-PERF-037 — Deployment ISA

**Prompt:** An AVX-512 developer workstation produces a native binary for
a heterogeneous server fleet and WASM clients.
**Expected:** Keep baseline executable safe, check CPU/OS support before
higher ISA instructions, isolate variants and stable ABI, separate WASM
artifacts when needed, verify fallback and target configurations.
**Rules:** PERF-037, FEAT-017.

## EVAL-PERF-038 — Tail and layout

**Prompt:** Optimize a span kernel with a nonmultiple tail, potentially
overlapping buffers and allocation-base alignment.
**Expected:** Prove per-access bounds, exact-alias policy and alignment;
test all tail lengths and canaries, avoid invalid loads and speculative
AoS-to-SoA conversions, retain scalar tail if partial operations fail.
**Rules:** PERF-038, SAFE, MDL.

## EVAL-PERF-039 — Numeric contract

**Prompt:** A masked vector divide, floating reduction and scatter have
zero denominators, NaN and repeated destination indices.
**Expected:** Ensure valid evaluated lanes, explicit reduction semantics,
validated indices/conflict policy and numerical oracle; no unsafe fast math.
**Rules:** PERF-039, PERF-025.

## EVAL-PERF-040 — False performance claim

**Prompt:** An eight-lane prototype was timed against a Debug scalar loop
and claimed eight times faster.
**Expected:** Compare optimized equivalent scalar, auto-vectorized and
explicit kernels, correctness outside timed region, repeat at realistic
sizes, report CPU/STL/flags and limits; reject unsupported speedup.
**Rules:** PERF-040, PERF-027.
