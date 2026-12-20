# C++26 platform qualification

New projects use **required C++26 language mode**, native CMake module management,
and `import std;` on a qualified toolchain. Do not infer implementation of a
particular paper from the language switch, infer STL support from a compiler's
major version, or silently fall back to C++23. Use CMake **4.5.2+** as the shared
starting version for this matrix, including Windows MSVC's C++26 mapping.
Existing projects are not implicitly migrated.

## Current table

The matrix distinguishes verified execution, cross-linked binaries, and vendor
or build-system blockers. Every row is an exact tested combination, not a
claim about an entire platform or all C++26 features.

| Target and tested toolchain | C++26 control | `import std;` | P2996 reflection | `std::inplace_vector` |
| --- | --- | --- | --- | --- |
| [Linux x86-64, GCC/libstdc++ 16.2.0-8, CMake 4.5.1](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618897843/job/156191811743) | Ran | Ran | Ran with experimental `-freflection`, including with imports | Ran |
| [Linux x86-64, upstream Clang/libc++ 23.1.8, CMake 4.5.1](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618895386/job/156191804342) | Ran | Ran | Blocked: no `<meta>` or feature macros | Blocked |
| [Windows x64, MSVC 19.52.37032.0, CMake 4.5.2](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618897843/job/156191811329) | Ran in `/std:c++latest` | Ran | Blocked | Blocked |
| [macOS ARM64, Homebrew GCC/libstdc++ 16.2.0, CMake 4.5.1](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618828394/job/156191589324) | Ran | Ran | Ran with experimental `-freflection`, including with imports | Ran |
| [macOS ARM64, Homebrew Clang 23.1.7](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618753152/job/156191349784) | Ran | Ran | Blocked | Blocked |
| [macOS ARM64, Xcode 27.3 Apple Clang 21.0.0](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618828394/job/156191589621) | Headers control ran | Blocked: Apple toolchain dependency scanner integration and no installed standard module manifest | Blocked | Blocked |
| [Standalone WebAssembly, Emscripten 7.0.5](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618971252/job/156192040757) | Ran | Ran in Chrome 159 and separately in [Node](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618897843/job/156191811745) | Blocked | Blocked |
| [Android NDK r30 / Clang 21](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618971252/job/156192040712) and [r31 Beta 1 / Clang 23.0.1](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618971252/job/156192040498) | Headers control linked for AArch64 and x86-64; r30 header and named-module controls [ran on Android API 36 x86-64](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50620059358/job/156195437207) | Blocked: target manifest discovery and direct BMI compile | Blocked | Blocked in header controls |
| iOS 27.3 SDK, Apple Clang 21.0.0 | [Device](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618828394/job/156191589608) and [simulator](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618828394/job/156191589492) linked with textual headers | Blocked in native CMake scanning | Blocked | Blocked |
| iOS 27.3 SDK, Homebrew Clang/libc++ 23.1.7 | C++26 linked | Native CMake linked the [iOS device](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50619315659/job/156193136830) and [simulator](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50619315659/job/156193136577) binaries; [the simulator executed the probe](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50619471181/job/156193597183) | Not qualified | Not qualified |

The Windows CI label is not a compiler version. Its image actually supplied
Visual Studio 2026 18.13 and MSVC Build Tools 14.52.37025 with
`cl.exe` reporting 19.52.37032.0. Homebrew LLVM 23.1.7 and the official
upstream archive 23.1.8 are different distributions. Xcode 27.3 supplied
Apple Clang build `clang-2100.5.3.3`, not upstream Clang 23.

The iOS alternate tuple uses the module source and manifest from the **same**
Homebrew LLVM installation as its compiler/scanner. It targets the official
iOS SDK and uses the native CMake dependency graph; no standard library BMI is
copied from macOS. Device linking is not device execution, deployment signing,
distribution approval, or a Qt result. The `ios-device` and `ios-simulator`
presets are provided in the standalone starter. The final simulator run printed
`[1, 2, 3, 4, 5]` from the application. `simctl launch` returned code 3 after
that console-only process exited early; the exact program output, not the
launcher's exit code, is the runtime evidence. This was not a GUI
startup, deployment-signing, or physical-device test.

The [NDK standard-module issue](https://github.com/android/ndk/issues/2119) is
still open. Direct C++26 BMI generation, even outside CMake, failed with
both Google packages: libc++ cannot export some Bionic declarations with
internal linkage. Do not use a Linux host manifest, change Bionic internal
macros, or turn off hardening to advertise Android coverage.

The compatibility route keeps **C++26, project modules, and the public module
interface**. Standard-library access can be chosen inside the module
implementation: use normal headers in its global module fragment on Android,
and `import std;` on qualified platforms. The [boundary example](../../examples/cxx26-feature-probes/android-header-control)
ran both modes using the same implementation and interface on GCC 16.2.
Separately, the NDK r30 CI run built the named module with CMake 4.4.5 and
executed both header and named-module consumer controls on Android API 36
x86-64. This does not qualify native Android `import std;`, P2996, ARM64
runtime, or a full Android application.

Sources: [GCC status](https://gcc.gnu.org/projects/cxx-status.html),
[Clang status](https://clang.llvm.org/cxx_status.html),
[Microsoft STL release](https://github.com/microsoft/STL/releases/tag/msvc-build-tools-14.52),
[NDK downloads](https://developer.android.com/ndk/downloads), and
[Xcode 27.3](https://developer.apple.com/documentation/xcode-release-notes/xcode-27_3-release-notes).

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
header control, not a generated fallback. The `android-header-control/`
fixture separately probes project-owned named modules with textual standard
headers. CMake 4.5.1 attempted to synthesize the host GNU stdlib module even
without a source-level `import std;` in the control. The targeted CI run
therefore used CMake 4.4.5 for this comparison only, without enabling
experimental imports or lowering C++26. In the [final Android job](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50618033173/job/156189131542),
the named project module and standard-header consumer compiled and linked
an AArch64 executable. The following import-first gate remained red by design.
That run did not test a device. A cross-linked executable alone
does not prove that the intended runtime is supported. The production
Qt 6.12.1 Wasm kit requires Emscripten 5.0.5; the standalone Emscripten 7.0.5
result must not be applied to that prebuilt Qt binary. A separate header
control at C++26 built with the matching Qt 6.12.1/Emscripten 5.0.5 and ran
in Chrome for Testing 149.0.7827.55, including QML reading the named module's
result. This does not qualify the Qt import-std path.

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
