# Executable SIMD reference

C++26 uint32_t modulo addition: scalar-source baseline (auto-vectorization
disabled for GCC/Clang), ordinary optimized source, native-width explicit
std::simd block operations, scalar tail, and forced portable fallback.
Sizes must match; live input/output extents and no partial output overlap
are caller preconditions. Exact alias is allowed. The fixture intentionally
keeps backend-specific types out of the public interface. It uses ordinary
headers in isolated translation units to compare toolchain backends, not
as a replacement for the project's module-first production policy.

Tests use a scalar oracle, canaries, offset spans, zero/odd lengths, exact
aliases and uint32_t wraparound. Optional independent family probes cover
partial load/store and mask/select/reduce. They do not prove the whole
library, other element types, all ISA targets, FP or gather/scatter.

## Build and check

```sh
cmake -S . -B build/simd -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DAIMCPP_BUILD_SIMD_BENCHMARK=ON -DAIMCPP_VERIFY_QT_BASELINE=OFF
cmake --build build/simd --parallel 2 --target aimcpp_simd_vector_tests aimcpp_simd_fallback_tests aimcpp_simd_benchmark
ctest --test-dir build/simd -V -R '^simd_(vector|fallback)_tests$'
ctest --test-dir build/simd -V -R '^simd_benchmark$'
```

Use a supported compiler and matching runtime library. Build all targets
and run ctest -V -R '^simd_' to include any enabled optional-family tests.
The default standard path requires __cpp_lib_simd >= 202411L and actual
block API compile/link. An implementation with API but absent macro may
be investigated with -DAIMCPP_ENABLE_SIMD_PREVIEW=ON in a separate build.
It is not a production conformance claim. For a CI target intended to
guarantee the tested standard families, set -DAIMCPP_REQUIRE_STANDARD_SIMD=ON.
Use fresh build directories for changed compiler/STL/ISA/runtime flags.

## Observed limitation

On GCC 16.2.0 with its matching libstdc++ on the Linux x86-64 test host,
block addition with native width 4 and masks/reductions passed in the
opt-in preview, but the feature macro was not advertised. Partial
load/store compiled yet failed the executable canary/value oracle.
The kernel uses a scalar tail; the unsupported family is reported and is
not registered as a passed CTest. The tested Clang 23.1.6 configuration
did not compile the current block API, so fallback is used. This is
configuration-specific evidence, not a compiler-wide support table.

The benchmark is an opt-in synthetic illustration, not a regression
threshold. Release optimization, identical workloads, separate units,
warmup, nine samples per size, rotating order and correctness outside
the timed region. Capture CPU/compiler/STL/flags and inspect assembly
before claiming speedup. Fallback results are not explicit SIMD results.
