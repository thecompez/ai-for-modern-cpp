# Standard library modules: qualification matrix

Snapshot: 2026-12-20. **Verified** means the stated compiler and STL, generator,
configuration and target actually compiled, linked, and ran the fixtures.
**Partial** describes observed build/discovery coverage without full acceptance.
**Unsupported** is scoped to a tested failure or a documented generator
restriction. **Untested** never means supported or unsupported.

## Current upstream releases (not test evidence)

| Component | Stable release observed | Published status |
| --- | --- | --- |
| GCC / libstdc++ | [GCC 16.2](https://gcc.gnu.org/) with libstdc++ 16.2 | GCC 16 ships standard library modules; GCC's [modules manual](https://gcc.gnu.org/onlinedocs/gcc-16.2.0/gcc/C_002b_002b-Modules.html) documents compiler constraints. |
| LLVM / libc++ | [LLVM 23.1.8](https://github.com/llvm/llvm-project/releases/tag/llvmorg-23.1.8) | libc++ documents [module installation and constraints](https://libcxx.llvm.org/Modules.html). Its guide still labels the libc++ feature/configurations experimental; CMake's own integration status is separate. |
| MSVC / Microsoft STL | [Build Tools 14.52](https://learn.microsoft.com/en-us/cpp/overview/what-s-new-for-msvc?view=msvc-180), VS 2026 18.12 | The [Microsoft tutorial](https://learn.microsoft.com/en-us/cpp/cpp/tutorial-import-stl-named-module) documents `std` and `std.compat`; check the actual installed toolset and language mode. |
| Apple Clang / Apple libc++ | [Xcode 27.3 (27C47)](https://developer.apple.com/news/releases/release-20261214h/) | The [bundled SDKs](https://developer.apple.com/xcode/system-requirements/) include macOS 27.3 and iOS 27.3. Apple's [support table](https://developer.apple.com/xcode/cpp/) separates SDK/compiler features from runtime deployment availability. Do not equate Apple Clang versioning with upstream LLVM or infer named-library-module packaging from a feature table. |
| CMake | [4.5.2](https://github.com/Kitware/CMake/releases/tag/v4.5.2) | [CMake 4.5](https://cmake.org/cmake/help/v4.5/release/4.5.html) graduated integration; the [manual](https://cmake.org/cmake/help/v4.5/manual/cmake-cxxmodules.7.html) documents Ninja only for `import std`, unlike application-module support. |
| Ninja | [1.13.2](https://github.com/ninja-build/ninja/releases/tag/v1.13.2) | Used in the Linux and WebAssembly experiments below. |
| Android NDK | [r30 / 30.0.16248370](https://developer.android.com/ndk/downloads) | r31 beta 1 is pre-release. NDK uses [libc++](https://developer.android.com/ndk/guides/cpp-support); verify shipped standard module sources and metadata for the actual release and ABI. |
| Emscripten | [emsdk 7.0.5](https://raw.githubusercontent.com/emscripten-core/emsdk/main/emscripten-releases-tags.json) | Latest manifest alias; do not infer packaging on this release from the older local SDK. |

## Reproducible target results

The source is [the standalone qualification](../../examples/stdlib-modules/README.md).
The reference test environment was Debian 13 x86-64. No test was run on an
Apple, Windows or Android host. Do not publish BMIs compiled by these probes.

| Target | Exact evidence and reproduction | Decision |
| --- | --- | --- |
| Linux x86-64 | Debian GCC `16.2.0-8` and matching libstdc++, CMake `4.5.1` and `4.5.2`, Ninja `1.13.2`, Debug, default native libstdc++ module discovery. Commands below. | **Verified**: C++23 5/5, C++26 6/6; clean parallel startup, incremental rebuild of project module fixture, and no-op reuse. The C++26 fixture executes `inplace_vector`; `flat_map` is also exercised (a C++23 feature). |
| Linux Clang | LLVM/libc++ 23.1.8 published status only here; no clean link/run on that complete installed tuple. | **Untested** in this report. |
| Windows x86-64 | From an x64 developer shell, use Ninja plus `-DCMAKE_CXX_COMPILER=cl` and independent 23/26 build directories. Verify the C++26 mode accepted by CMake and the actual Microsoft STL. | **Untested** with native MSVC in this report. Visual Studio generator `import std` is **unsupported** by the cited CMake manual; do not confuse it with Ninja + MSVC. |
| macOS | Use Ninja with an explicitly selected Apple Clang + SDK or upstream LLVM + matched libc++; pin architecture, SDK and `CMAKE_OSX_DEPLOYMENT_TARGET`. Run both language-mode probes where available. | **Untested** for Xcode 27.3 and for upstream LLVM on macOS. The Apple and upstream compiler rows are not interchangeable. |
| iOS (device/simulator) | Separate Ninja builds using `-DCMAKE_SYSTEM_NAME=iOS`, the selected `CMAKE_OSX_SYSROOT`, architecture and minimum deployment; transfer/run a compatible harness on the matching target. | **Untested**. Xcode generator capability is not evidence for standard library imports. |
| Android arm64 | Select NDK r30 with its `build/cmake/android.toolchain.cmake`, `-DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-28`, then run linked binaries on the corresponding device/emulator. | **Untested**. [NDK discussion #2111](https://github.com/android/ndk/discussions/2111) concerns earlier user attempts; its copied host module sources are not a qualifying solution. |
| WebAssembly | Emscripten `7.0.5` (emsdk release tag `5ae2b4675db7bf3f066f9b2c74f6e45837e2c0dd`), Clang `24.0.0git` (`57e4f60633e86b57c995d8415ee79b26f9f30c7c`), driver `8a4769663e53a3b44b1da03809cb079b45e032a4`, packaged libc++/wasm32 sysroot, CMake `4.5.1` and `4.5.2`, Ninja `1.13.2`, Node `24.24.0`. Default discovery on both tested CMake patch releases and both language modes failed at dyndep with empty `CMAKE_CXX_STDLIB_MODULES_JSON`; supplying the unmodified installed target manifest resolved that stage. | **Verified C++23 with the installed manifest**: 5/5 run under Node on both CMake releases; 4.5.2 also passed the parallel, incremental and no-op checks. **Partial C++26**: the same five common fixtures passed under Node; full acceptance is blocked because packaged libc++ does not advertise or export `std::inplace_vector`. No browser run is implied. |

Linux reproduction (repeat in a fresh directory for `23` and `26`):

```sh
cmake -S examples/stdlib-modules -B out/stdlib-23 -G Ninja \
  -DCMAKE_CXX_COMPILER=/path/to/g++-16 -DCMAKE_BUILD_TYPE=Debug \
  -DAIMCPP_PROBE_STANDARD=23
cmake --build out/stdlib-23 --parallel 3
ctest --test-dir out/stdlib-23 --output-on-failure --no-tests=error
cmake --build out/stdlib-23 --parallel 3
```

Use the packaged GCC runtime with the selected driver. The reference
non-system installation set its matching library directory in
`LD_LIBRARY_PATH`. No build-generated metadata or manual BMI generation was
used. Ninja's generated build shows P1689 dependency data, module maps,
synthesized `std`/`std.compat` BMI edges and the named partition edge.

Wasm reproduction with the **installed 7.0.5 target** manifest (use a new
build tree per language mode; no legacy gate). First run without the metadata
override to test discovery. If native discovery fails, use the existing
manifest below; never borrow the LLVM host manifest or copy module sources
from another SDK. Older 5.0.5 failed discovery in both language modes and its
install had no target module sources, so it did not qualify. See
[Emscripten issue #24221](https://github.com/emscripten-core/emscripten/issues/24221)
for upstream history.

```sh
cmake -S examples/stdlib-modules -B out/wasm-23 -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$EMSCRIPTEN/cmake/Modules/Platform/Emscripten.cmake" \
  -DCMAKE_CXX_STDLIB_MODULES_JSON="$EMSCRIPTEN/cache/sysroot/lib/wasm32-emscripten/libc++.modules.json" \
  -DCMAKE_CROSSCOMPILING_EMULATOR=node -DAIMCPP_PROBE_STANDARD=23
cmake --build out/wasm-23 --parallel 3 --verbose
ctest --test-dir out/wasm-23 --output-on-failure --no-tests=error
```

On Linux/GCC 16.2 the negative exploratory include-order test
(`import std;` followed by textual `<cassert>`) failed inside
`bits/c++config.h` with duplicate inline definitions. The include-before-import
form and separate no-macro-import fixture both passed. This is evidence for the
tested integration, not a universal language rule. GCC discusses related
ordering failures in [bug 120323](https://gcc.gnu.org/pipermail/gcc-bugs/2025-May/914846.html);
that issue is not asserted to be the same defect.

Use the selected toolchain documentation and repeat the complete configure,
compile, link and runtime gate for every architecture or configuration you
intend to promise. The matrix records what was observed, not a support promise.

## Measured build costs

See [the benchmark and raw data](../../examples/stdlib-modules/benchmark/README.md)
for an equivalent header-versus-import workload (three repetitions, one and
four jobs). This small GCC fixture paid a cold-build time and memory premium
for BMI generation. Reusing the BMI helped the serial incremental case but
did not improve the four-job incremental median. This is not a performance
prediction for another project or toolchain.

## Commands for target rows not run here

Use a fresh build tree for every mode and target. These are starting commands,
not evidence. For Windows run the first line in an x64 MSVC developer prompt.
For iOS, select the corresponding SDK and deployment minimum (the example uses
the simulator); for Android, supply the official NDK path.

```sh
cmake -S examples/stdlib-modules -B out/win23 -G Ninja -DCMAKE_CXX_COMPILER=cl -DAIMCPP_PROBE_STANDARD=23

cmake -S examples/stdlib-modules -B out/mac23 -G Ninja -DCMAKE_CXX_COMPILER="$(xcrun --find clang++)" \
  -DCMAKE_OSX_SYSROOT="$(xcrun --sdk macosx --show-sdk-path)" -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=27.3 -DAIMCPP_PROBE_STANDARD=23

cmake -S examples/stdlib-modules -B out/ios-sim23 -G Ninja -DCMAKE_SYSTEM_NAME=iOS \
  -DCMAKE_OSX_SYSROOT=iphonesimulator -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=27.3 -DAIMCPP_PROBE_STANDARD=23

cmake -S examples/stdlib-modules -B out/android23 -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-28 -DAIMCPP_PROBE_STANDARD=23
```

Build and test each configured tree as in the Linux recipe; Android and iOS
need the real target or a matching emulator/simulator for runtime evidence.
Repeat with `-DAIMCPP_PROBE_STANDARD=26` in an independent tree; record
actual compiler build IDs, SDK and runtime versions rather than assuming that
the C++26 language mode exports the required library facilities.

Host availability: no Windows, macOS, iOS or Android device or runner was
available for this evidence run. The isolated GitHub qualification workflow
is opt-in and not claimed to have run in the hosted runner; the exact runner
script was separately executed on Linux GCC 16.2.0/CMake 4.5.1.
