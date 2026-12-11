# Optional Compiler-Assisted Pre-Safety

Pre-Safety is a project-owned opt-in build policy, not an ISO language mode,
WG21 Safety Profile, borrow checker or proof of absence of undefined behavior.
SAFE-001 through SAFE-020 remain mandatory even when the switch is OFF.
Use the canonical SAFE-021–SAFE-028 and BLD-018–BLD-019 rules.

## Integration

Copy `cmake/AimcppPreSafety.cmake` from the pinned knowledge revision into
the consuming project. After declaring each applicable project-owned C++
target, invoke:

```cmake
include(cmake/AimcppPreSafety.cmake)
aimcpp_enable_pre_safety(app_core)
aimcpp_enable_pre_safety(app)
```

Configure a separate build directory:

```bash
cmake -S . -B build/pre-safety -G Ninja -DENABLE_PRE_SAFETY=ON -DAIMCPP_PRE_SAFETY_PROFILE=STRICT
cmake --build build/pre-safety
ctest --test-dir build/pre-safety --output-on-failure --no-tests=error
```

The module does not set the C++ standard, change the module architecture or
modify global compiler flags. OFF is the default. BASIC is the default
selected profile. The reference applies the module to its primary core,
executable and core test, plus the native policy CLI and its module, not unrelated reference fixtures.

| Profile | GCC | Clang/AppleClang (GNU frontend) | MSVC |
|---|---|---|---|
| BASIC | selected lifetime and initialization diagnostics | selected dangling, return, bounds and initialization diagnostics | selected fatal compiler diagnostics, stack protection |
| STRICT | adds bounds, reference and null diagnostics | requires permissive lifetime analysis | SDL and Control Flow Guard |
| AUDIT | adds experimental C++ -fanalyzer | adds clang-tidy for Ninja/Makefiles | adds /analyze; optional explicitly supplied ruleset |
| EXPERIMENTAL | same analyzer; no WG21 profile implementation | adds experimental invalidation warnings | no experimental backend; explicit unavailable result |

The MSVC hardening probe uses the actual vector header, the STL update
version (VS 2022 17.14 or newer) and the enabled vector hardening control.
A version header alone need not expose the hardening macros. See
https://github.com/microsoft/STL/wiki/VS-2022-Changelog#vs-2022-1714 and
https://github.com/microsoft/STL/wiki/STL-Hardening.
A successful probe establishes compilation, not Windows runtime rejection.

The profiles are not equivalent detection guarantees. Some GCC diagnostics
depend on optimization; test Debug and optimized configurations. Clang's
lifetime analysis is incomplete. MSVC /analyze is not automatic activation of
all Core Check rules. clang-cl is not supported by this module. Experimental
diagnostics can produce false positives and require explicit selection.
Do not suppress findings simply to obtain a successful build.

## Independent options

- `ENABLE_PRE_SAFETY`: OFF by default; ON enables the selected profile.
- `AIMCPP_PRE_SAFETY_HARDENING`: ON when Pre-Safety is enabled. Selects
  libstdc++ assertions, libc++ extensive mode, or supported MSVC STL hardening
  after probing the configured STL. These checks may terminate at runtime.
- `AIMCPP_PRE_SAFETY_REQUIRE_SUPPORT`: ON by default; missing selected
  capabilities fail configuration. OFF emits explicit NOT VERIFIED warnings.
- `AIMCPP_PRE_SAFETY_SANITIZER`: OFF, ADDRESS, ADDRESS_UNDEFINED or THREAD.
  Use separate build directories; do not combine ASan and TSan. MSVC has only
  ADDRESS here and requires CMake 4.0+ with CMP0184 NEW before project(). A compile/link probe does not verify
  runtime operation. Apply instrumentation to final linked consumers as well
  as the participating static/object libraries.
- `AIMCPP_PRE_SAFETY_MSVC_RULESET`: optional existing ruleset path for AUDIT;
  Set `Esp.Extensions=CppCoreCheck.dll` in the MSVC developer environment
  for configuration and build; verify exact rule execution separately.

Apply hardening consistently to project-owned module producers, consumers,
tests and other translation units sharing STL-dependent interfaces. Check
ABI/ODR, prebuilt dependencies, generated Qt code and toolchain defaults.
The module intentionally rejects hardening on import-std targets without
separately qualified standard-library BMIs. Target-specific STL selection
requires independent integration instead of assuming the configure probe
matches it. Do not change vendor headers or BMI metadata. If annotations
are necessary, obey ATTR-013 and keep a portable fallback.

## Verification

Record compiler, frontend, version, standard library, profile, accepted flags,
target coverage and all unavailable checks. Require a clean safe-source build
and a negative compile test with the expected diagnostic, not just a failing
exit code. Hardening and sanitizers need independent runtime negative tests
before making runtime coverage claims. Run the standalone fixture in
`tests/fixtures/pre_safety` (C++20 intentionally, independent of modules)
and its CTest tests for the selected toolchain. The standalone fixture includes
a Clang STRICT scope-escape diagnostic test and, on native non-Windows builds,
an isolated bounds-hardening runtime test. ADDRESS and ADDRESS_UNDEFINED
on supported native non-Windows builds include exact diagnostic tests for
heap-use-after-free and (ADDRESS_UNDEFINED) signed integer overflow.
The ASan/UBSan fixture disables LeakSanitizer for its isolated checks; leak
coverage, Windows hardening and ThreadSanitizer require separate verification. This is not full product
qualification or a guarantee that other invalid code is rejected.

Migrate vendor facilities to standardized equivalents only after exact
standard status, compiler/STL availability, semantics, ABI and regression
evidence are established. Never claim WG21 adoption from a compiler flag.

## Upstream documentation

- [Clang lifetime safety](https://clang.llvm.org/docs/LifetimeSafety.html)
- [GCC warning options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html)
- [GCC analyzer options](https://gcc.gnu.org/onlinedocs/gcc/Static-Analyzer-Options.html)
- [libc++ hardening](https://libcxx.llvm.org/Hardening.html)
- [MSVC code analysis](https://learn.microsoft.com/en-us/cpp/build/reference/analyze-code-analysis)
- [MSVC AddressSanitizer](https://learn.microsoft.com/en-us/cpp/sanitizers/asan)
- [WG21 P3874](https://wg21.link/P3874) — proposal, not a guarantee of adoption.
