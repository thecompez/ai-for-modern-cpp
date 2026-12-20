# Standard library module qualification

This is an opt-in, standalone proof; the parent project's header-based build
and existing toolchain floor are not changed. Use CMake 4.5 or newer and a
supported Ninja generator. No experimental UUID or legacy
`CMAKE_CXX_MODULE_STD` property is used.

Configure separate build directories for rules and configurations. For example,
on a native machine with a qualified compiler selected on `PATH`:

```sh
cmake -S examples/stdlib-modules -B out/stdlib-23 -G Ninja -DAIMCPP_PROBE_STANDARD=23
cmake --build out/stdlib-23 --parallel 3
ctest --test-dir out/stdlib-23 --output-on-failure --no-tests=error

cmake -S examples/stdlib-modules -B out/stdlib-26 -G Ninja -DAIMCPP_PROBE_STANDARD=26
cmake --build out/stdlib-26 --parallel 3
ctest --test-dir out/stdlib-26 --output-on-failure --no-tests=error
```

Use a fresh build directory when changing compilers, standard libraries, SDKs,
architectures, targets, or compile settings. If the compiler's runtime library
is installed alongside a non-system driver, configure its runtime according to
the toolchain's own instructions; do not replace the system library. For a
cross target, pass its official CMake toolchain and run with a supported
emulator or on a real device. A successful link alone is not runtime evidence.

The fixtures independently exercise `import std;`, the global C spelling
from `std.compat`, named interfaces and implementations, a partition, global
module fragments, conventional headers and feature macros. The C++26 case
also requires the selected library's `std::inplace_vector`.

On GCC 16.2.0/libstdc++ 16.2, keep required standard headers before
`import std;` in an ordinary translation unit. In the tested tuple,
`#include <cassert>` after the import caused redefinitions of libstdc++
inline functions; the include-first form and a separate macro-absence
probe both passed. Treat this as a measured toolchain constraint, not a
general prohibition in ISO C++.
