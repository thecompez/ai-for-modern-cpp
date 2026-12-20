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
The Linux reference environment was Debian 13 x86-64. The macOS evidence
was collected on an Apple Silicon iMac. Do not publish BMIs compiled by these probes.

| Target | Exact evidence and reproduction | Decision |
| --- | --- | --- |
| Linux x86-64 | Debian GCC `16.2.0-8` and matching libstdc++, CMake `4.5.1` and `4.5.2`, Ninja `1.13.2`, Debug, default native libstdc++ module discovery. Commands below. | **Verified**: C++23 5/5, C++26 6/6; clean parallel startup, incremental rebuild of project module fixture, and no-op reuse. The C++26 fixture executes `inplace_vector`; `flat_map` is also exercised (a C++23 feature). |
| Linux Clang | LLVM/libc++ 23.1.8 published status only here; no clean link/run on that complete installed tuple. | **Untested** in this report. |
| Windows x86-64 | From an x64 developer shell, use Ninja plus `-DCMAKE_CXX_COMPILER=cl` and independent 23/26 build directories. Verify the C++26 mode accepted by CMake and the actual Microsoft STL. | **Verified for the C++23 starter** in the hosted x64 MSVC/Ninja run below; standalone C++26 remains untested. Visual Studio generator `import std` is **unsupported** by the cited CMake manual; do not confuse it with Ninja + MSVC. |
| macOS arm64, Apple Clang | Apple Clang `21.0.0` (`clang-2100.4.1.1`), `arm64-apple-darwin27.2.0`, macOS SDK `27.2`, CMake `4.5.1`, Ninja `1.13.2`. Both language modes configured but CMake generation rejected dependency scanning before compilation. | **Unsupported for the tested tuple**. Xcode 27.3 remains **untested**, as does Intel macOS. |
| macOS arm64, Homebrew LLVM | LLVM/Clang and `clang-scan-deps` `23.1.7`, Homebrew revision `23.1.7_1`, CMake `4.5.1`, Ninja `1.13.2`, Debug. Native discovery failed at dyndep; providing the installed Homebrew `libc++.modules.json` fixed it. The C++26 probe executable linked to macOS `/usr/lib/libc++.1.dylib` (`2200.32.0`), not Homebrew's bundled runtime. | **Verified C++23**: 5/5 on the first and incremental builds; no work on repeat. **Partial C++26**: 5/5 common tests passed after excluding the unavailable `std::inplace_vector` fixture. |
| macOS arm64, Homebrew GCC | Homebrew GCC/libstdc++ `16.2.0`, CMake `4.5.1`, Ninja, fresh build directory. The compiler reported a readable installed `libstdc++.modules.json`; a separate C++23 GUI-independent demo built and linked without an override. The reported Qt Creator kit required correcting the C compiler from `g++-16` to `gcc-16`. | **Partial**: configure/compile/link demonstrated by the terminal log. No standalone runtime log or complete C++26 result was supplied. The separate bundled CLion toolchain remains unqualified. |
| iOS (device/simulator) | Separate Ninja builds using `-DCMAKE_SYSTEM_NAME=iOS`, the selected `CMAKE_OSX_SYSROOT`, architecture and minimum deployment; transfer/run a compatible harness on the matching target. | **Untested**. Xcode generator capability is not evidence for standard library imports. |
| Android arm64 and x86-64 | Official Linux NDK r30 `30.0.16248370` (Clang `21.0.0`, `9f872551d3c681d06fd303b36f16ed5c274735eb`); CMake `4.5.1`, Ninja `1.13.2`, NDK toolchain, API 28, `ANDROID_STL=c++_static`, C++23 starter. Both Android ABIs scanned but dyndep failed with the missing `libstdc++.modules.json` resource diagnostic. The bundle has module sources and non-Android library manifests, not a matching Android-target manifest. | **Blocked on the tested tuple** before linking; no runtime claim. See [NDK discussion #2111](https://github.com/android/ndk/discussions/2111) for historical context, not a qualification workaround. |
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

## macOS/Homebrew reproduction

Do not change the default compiler or the system runtime to run this probe.
Use a fresh build tree and the manifest installed by the selected Homebrew
LLVM package. Run this from the repository root:

```sh
llvm="$(brew --prefix llvm)"
base="$(mktemp -d)/qualification"
cmake -DCXX="$llvm/bin/clang++" -DNINJA="$(command -v ninja)" \
  -DSTDLIB_MODULES_JSON="$llvm/lib/c++/libc++.modules.json" \
  -DRUN_ROOT="$base" -P examples/stdlib-modules/verify.cmake
```

With the tested tuple, the preceding script intentionally stops at the full
C++26 gate. To reproduce the partial result on that same build tree:

```sh
cmake --build "$base/build-26" --parallel 3 --target \
  std_vector std_compat std_macro_boundary std_macro_absence std_named_consumer
ctest --test-dir "$base/build-26" -E '^std\.cxx26\.facilities$' --output-on-failure --no-tests=error
otool -L "$base/build-26/std_vector"
```

This verifies the runtime selected by this configuration, not other
deployment targets or the configuration that explicitly links to Homebrew's
bundled runtime. Do not infer the available library features from the Clang
version alone.

## WebAssembly adoption floor and Android status

The standalone WebAssembly import-first starter uses Emscripten **7.0.5**
as its verified floor. Later SDKs still need the target's build and runtime
checks. Do not apply this floor to a prebuilt Qt/Wasm kit regardless of ABI:
the [Qt 6.12.1 kit](https://doc.qt.io/qt-6.12/wasm.html#installing-emscripten)
uses Emscripten 5.0.5 and remains blocked on the import path measured here.
Native browser proof belongs to the standalone starter, not this Qt/5.0.5
combination.

Android NDK r30 remains the [official LTS](https://developer.android.com/ndk/downloads).
The tested release did not produce a linked import-first Android binary; the
starter rejects substituting the build host's metadata. r31 beta 1 is a prerelease and failed the targeted test below. An Android release using the
existing toolchain therefore needs an explicitly approved header compatibility
profile or a separately qualified import-capable NDK. This does not remove
project-owned named modules.

## Android root-cause check (r30 and r31 Beta 1)

- **Driver versus target:** On the Linux host, the r30 NDK Clang driver
  preprocessed standard headers as GNU `libstdc++` with no target option.
  With `--target=aarch64-linux-android28` and the Android sysroot it used
  `libc++` (`_LIBCPP_VERSION=210000`). Ordinary standard headers compiled
  and linked an AArch64 Android executable at APIs 28 and 36 on both NDKs.
- **CMake discovery:** With the official Android toolchain, CMake 4.5.2
  reported `libstdc++` for both NDKs even though the generated target was
  Android. Repeating the probe with explicit Android target, sysroot and
  libc++ flags corrected that identification, but the subsequently
  discovered manifest belonged to `x86_64-unknown-linux-gnu`, not Android.
  The Linux archives contain vendor module sources and non-Android
  manifests, not a matching Android target manifest. The stock r30
  generic manifest path is a symlink to the GNU/Linux host manifest.
  [Kitware's Clang discovery implementation](https://github.com/Kitware/CMake/blob/v4.5.2/Modules/Compiler/Clang-CXX-CXXImportStd.cmake)
  selects the manifest name using the detected STL and asks the driver to
  locate it.
- **Target library integration:** An independent BMI precompile of the
  NDK-provided `std.cppm` using Android Clang directly, with the actual
  Android target/sysroot and without any CMake or host manifest, failed for
  APIs 28 and 36 with both r30 (Clang 21.0.0) and r31 Beta 1 (Clang 23.0.1).
  The vendor C++ module tries to export C classification functions such as
  `isalnum` that the target's [Bionic `ctype.h`](https://android.googlesource.com/platform/bionic/+/main/libc/include/ctype.h)
  declares as inline functions with internal linkage. This failure remains
  if the CMake discovery mistake is removed. It concerns the combination
  of the shipped libc++ module interface and Bionic, not an inability of
  Android Clang to compile ordinary C++ against libc++.

These were Linux-hosted AArch64 cross-build diagnostics on the official
NDK Linux archives; both release checksums were verified. The header
control was linked, not run on an Android device. No SDK file was edited.
A fixed manifest alone would not resolve the direct BMI failure. The
[prerelease](https://github.com/android/ndk/releases/tag/r31-beta1) did not
qualify; keep a declared standard-header compatibility profile for Android
if required rather than copying manifests, patching Bionic or disabling
module scanning.

## Import-first starter matrix

The [starter](../../examples/import-std-starter/README.md) is a runnable
new-project deliverable, not just a version check. The
[`Import-first starter matrix`](../../.github/workflows/import-std-starter.yml)
includes Windows/MSVC, Linux/GCC, macOS/Homebrew Clang, Android NDK and
WebAssembly/Emscripten. A workflow definition alone does not qualify a target.
The [first hosted run](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50612963864)
built the C++23 starter and checked the expected runtime output on four
targets. It tested commit `780092a59a1f5440906c22280467f87da2cfd25d`.

| Hosted target | Exact toolchain and result |
| --- | --- |
| [Windows x64](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50612963864/job/156173245734) | VS 2026 Microsoft STL and MSVC `19.52.37032.0`, CMake `4.5.0`, Ninja `1.13.2`: **built and ran**, 1/1. This was the C++23 starter, not complete C++26 qualification. |
| [Linux x86-64](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50612963864/job/156173245465) | GCC/libstdc++ `16.2.0-8`, CMake `4.5.1`, Ninja `1.13.2`: **built and ran**, 1/1. The same starter also passed locally. |
| [macOS arm64](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50612963864/job/156173245811) | Homebrew Clang `23.1.7_1`, CMake `4.5.1`, Ninja `1.13.2`, system libc++ `2100.43.0`: **built and ran**, 1/1. The starter located the installed manifest automatically. This does not qualify Homebrew GCC on macOS, Intel macOS, or an IDE's independently configured kit. |
| [WebAssembly](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50612963864/job/156173245680) | Emscripten `7.0.5` with its original target manifest, CMake `4.5.1`, Ninja `1.13.2`: **built and ran in Node**, 1/1. This hosted job was Node, not a browser; see separate browser evidence below. |
| [Android](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50612963864/job/156173245622) | First hosted job stopped before configuration because `sdkmanager` was not on the runner. The official NDK download now avoids that setup dependency. In the [rerun](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50613217625/job/156174081658), the official NDK installed and configured, but CMake selected host GCC's `/usr/include/c++/15/bits/std.cc`; scanning failed on `bits/stdc++.h`. The starter now fails at configure unless an Android-target vendor manifest is explicitly selected, preventing this host-stdlib mix. No Android link/run passed. |


The exact Emscripten 7.0.5 starter artifact also passed a separate Linux
headless Chrome for Testing `159.0.8154.112` smoke check. It was served over
loopback with `emrun`; the actual `starter.wasm` response was
`application/wasm` and execution produced `[1, 2, 3, 4, 5]` in the DOM.
[Reproduction](../../examples/import-std-starter/README.md#browser-smoke-check).
This is not a Safari, Firefox or complete browser compatibility claim.

The macOS IDE failure was traced to toolchain selection: the CLion
configurations showed bundled CMake 4.3.1, below the 4.5 native integration
floor. The maintainer reported CLion working after the setup correction;
that report does not replace the versioned compiler/stdlib acceptance runs.

## Measured build costs

See [the benchmark and raw data](../../examples/stdlib-modules/benchmark/README.md)
for an equivalent header-versus-import workload (three repetitions, one and
four jobs). This small GCC fixture paid a cold-build time and memory premium
for BMI generation. Reusing the BMI helped the serial incremental case but
did not improve the four-job incremental median. This is not a performance
prediction for another project or toolchain.

## Configure starting points for other target tuples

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

Host availability: no iOS or Android device or runtime runner was
available for these results. The Android SDK was cross-tested on Linux. The isolated GitHub qualification workflow
is opt-in and not claimed to have run in the hosted runner; the exact runner
script was separately executed on Linux GCC 16.2.0/CMake 4.5.1.
