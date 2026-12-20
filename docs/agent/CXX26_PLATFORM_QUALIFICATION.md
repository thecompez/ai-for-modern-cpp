# C++26 platform qualification

New projects use **required C++26 language mode**, native CMake module management,
and `import std;` on a qualified toolchain. Do not infer implementation of a
particular paper from the language switch, infer STL support from a compiler's
major version, or silently fall back to C++23. Use CMake **4.5.2+** as the shared
starting version for this matrix, including Windows MSVC's C++26 mapping.
Existing projects are not implicitly migrated.

## Current table

The table distinguishes compiling in the requested mode, importing the
standard module, and actual compile/link/run verification of feature probes.
“Runtime” means the indicated test runtime, not necessarily a product build.

| Target and toolchain | C++26 mode | `import std;` | P2996 reflection | `std::inplace_vector` |
| --- | --- | --- | --- | --- |
| Linux x86-64, GCC/libstdc++ 16.2 | Pass | Pass | Pass with experimental `-freflection`, including combined with `import std;` | Pass |
| Windows x64, MSVC 19.52.37032.0, CMake 4.5.2 | Pass in the Qt/C++26 probe | Pass in the Qt, C++26 probe | Not qualified | Not qualified |
| macOS ARM64, Homebrew Clang 23.1.7 | Pass in both console and Qt probes | Pass with Homebrew's installed manifest | No upstream Clang P2996 implementation reported | Blocked in the tested tuple |
| WebAssembly, Emscripten 7.0.5 | Pass in the standalone probe | Pass in Node with target manifest | No upstream Clang P2996 implementation reported | Blocked in the tested tuple |
| Android, NDK r30 / Clang 21; r31 Beta 1 / Clang 23 | See Android-specific control below | Blocked: discovery and Bionic exports | No upstream Clang P2996 implementation reported | Not qualified |
| iOS | Not qualified | Not qualified | Not qualified | Not qualified |

Sources: [GCC feature status](https://gcc.gnu.org/projects/cxx-status.html),
[Clang feature status](https://clang.llvm.org/cxx_status.html),
[Microsoft language feature status](https://learn.microsoft.com/en-us/cpp/overview/visual-cpp-language-conformance?view=msvc-180),
[standard-library and Android evidence](STDLIB_MODULE_QUALIFICATION.md), and
[Qt desktop/Wasm evidence](../../examples/qt-import-std/README.md).
GCC's experiment is not an unconditional ABI or portability guarantee.

## Run the individual probes

```sh
cmake -S examples/cxx26-feature-probes -B out/features -G Ninja \
  -DCMAKE_CXX_COMPILER=/path/to/c++ -DPROBE_REFLECTION=ON
cmake --build out/features --parallel 3 --target cxx26_language cxx26_import
ctest --test-dir out/features -R '^cxx26[.](language|import_std)$' --output-on-failure --no-tests=error
cmake -DPROBE_BUILD_DIR="$PWD/out/features" -P examples/cxx26-feature-probes/RunOptional.cmake
```

The first tests verify the requested mode and module interoperability. The
optional script reports each library/reflection build or runtime blocker
independently; a successful script invocation does not mark them all green.
Reflection uses the P2996 language and library feature macros and actually
reflects a member name. On GCC, the reflection test uses the compiler's
documented option; the ordinary mode and import probes do not use it.

For cross targets, use the official SDK's toolchain and runtime emulator.
The Android comparison source `android_headers.cpp` is a separately selected
header control, not a generated fallback. A cross-linked executable alone
does not prove that the intended runtime is supported. The production
Qt 6.12.1 Wasm kit requires Emscripten 5.0.5; the standalone Emscripten 7.0.5
result must not be applied to that prebuilt Qt binary.

## Acceptance for real projects

- Keep C++26 in both the regular and explicitly selected compatibility
  profiles. If a required toolchain cannot build the selected mode, report it.
- A required feature must compile, link, and run where applicable on every
  claimed target; for compile-time reflection, also test representative
  generated behavior. Require real product tests after standalone probes.
- If reflection is mandatory in shared code, do not declare that code
  portable on an unqualified compiler. An explicitly approved metadata
  provider can put generated stable data behind the same contract, but
  does not make those compilers support P2996.
- For Android, do not use the host's libstdc++ or patch the shipped Bionic
  headers. A separately approved standard-header profile may preserve
  named project modules on a qualified toolchain until imports qualify.
