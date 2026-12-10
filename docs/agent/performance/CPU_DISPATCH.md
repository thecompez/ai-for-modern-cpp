# CPU Dispatch And Portability

PERF-037, FEAT-017, PLT. The native std::simd vector width follows the
compile-time target, not guaranteed runtime CPU capabilities. Keep vector
types internal; public ABI uses stable spans/value contracts. Do not ship
a global -march=native binary to unknown deployment hosts.

| Target | Potential ISA paths | Deployment decision |
|---|---|---|
| x86/x86-64 | SSE2, AVX2, AVX-512 | Baseline target plus feature/OS-state checked variants |
| ARM/AArch64 | NEON/Advanced SIMD, SVE, SVE2 | Verify architecture, ABI, feature availability and vector-length model |
| WebAssembly | SIMD128 | Build separately; choose compatible module before instantiation |
| Other or unsupported | Portable scalar | Maintain equivalent behavior |

If deployment actually needs multi-ISA dispatch, compile separate kernels
with target-specific flags or verified compiler multiversioning. Resolve
once using supported platform facilities and CPU/OS checks (x86 AVX
requires OS-managed extended register state as well as CPU features;
Linux ARM can use getauxval/HWCAP where appropriate). Don't execute a
higher-ISA instruction before checking. On Apple use the supported platform
capability model. On WASM, a scalar branch inside an unsupported SIMD
module does not guarantee that module can be validated/loaded.

Test each variant on matching hardware/emulator with documented limits,
forced fallback, unsupported-feature selection and ABI boundaries.
Standard SIMD is not a runtime dispatcher. Native widths and alignment may
change with build flags; do not export implementation-dependent SIMD ABI
across shared-library/plugin boundaries. SVE scalable vector support is
toolchain-specific, not guaranteed by a fixed-width C++ vector abstraction.
This guide does not claim the reference fixture implements runtime dispatch.
