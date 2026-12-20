# Qt Quick and `import std;` qualification

A native Qt/QML integration probe, separate from the console starter. A named
C++ module computes a median using `import std;`. A conventional C++ QObject
bridge exposes the result; QML loads a visible Window with the computed text.
The process prints `QT_IMPORT_STD_PASS: Median: 3` only after checking the
window, the actual Text property and QML loading warnings.

```sh
cmake -S examples/qt-import-std -B out/qt-import-std -G Ninja \
  -DCMAKE_PREFIX_PATH=/path/to/Qt/6.12.1/<kit> \
  -DCMAKE_CXX_COMPILER=/path/to/c++
cmake --build out/qt-import-std --parallel 3
ctest --test-dir out/qt-import-std --verbose --no-tests=error
cmake --build out/qt-import-std --target all_qmllint
```

Use CMake 4.5+ and an already qualified standard library/compiler. For Homebrew
LLVM, if native discovery fails, provide the installed
`CMAKE_CXX_STDLIB_MODULES_JSON` as described in the
[qualification matrix](../../docs/agent/STDLIB_MODULE_QUALIFICATION.md).
C++26 is the default. Use a fresh build tree when selecting the optional
`-DQT_IMPORT_STD_STANDARD=23` control comparison. The probe tests Qt
integration only; it is not a check of every new C++26 library facility.

This proof intentionally keeps `Q_OBJECT` and `QML_ELEMENT` in ordinary
header/implementation files. It does not test putting `Q_OBJECT` in a
`.cppm` interface; CMake documents Qt 6.13+ for that specific AUTOMOC path.

## Confirmed observations

- Linux x86-64: Qt 6.12.1, GCC/libstdc++ 16.2.0, CMake 4.5.1, Ninja 1.11.1.
  The C++23 clean build generated moc, QML registration and cache sources;
  the core test, window/property test and QML lint passed. A fresh C++26
  build with the same stack also passed both tests and QML lint; this is
  not a test of the entire C++26 standard library.
- Official Qt 6.12.1 WebAssembly single-thread kit: its supported Emscripten
  5.0.5 tuple configured and scanned C++ dependencies, but the `import std;`
  build failed at Ninja dyndep: `CMAKE_CXX_STDLIB_MODULES_JSON set to empty string`.
  Use this SDK's matching Qt host tools; never reuse a host manifest.
- A separately edited WebAssembly control replaced only the core's
  `import std;` with `<algorithm>` and `<array>` in a global module fragment.
  The named project module, Qt C++ bridge, moc and QML remained unchanged.
  It built with the same Qt/Emscripten tuple and produced the marker in
  Chrome for Testing 149.0.7827.55. This does **not** qualify the import build
  or silently change the starter's strategy.
- Do not mix the Qt 6.12.1 prebuilt kit with the standalone starter's
  Emscripten 7.0.5 just because the console browser test passed. Qt requires
  matching the compiler it used for the binary package; see
  [Qt for WebAssembly](https://doc.qt.io/qt-6.12/wasm.html#installing-emscripten).

- Android: [Qt 6.12's supported NDK](https://doc.qt.io/qt-6.12/android.html#supported-configurations)
  is r30. The separate standard-library probe failed under that SDK before
  linking. No Qt Android application runtime result is implied.

## Hosted desktop tests

- [macOS ARM64](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50615062433/job/156179877090):
  Qt 6.12.1, Homebrew Clang 23.1.7, CMake 4.5.1; both C++23 and C++26 passed
  2/2 runtime tests and QML lint. The C++26 test is the same module/Qt boundary,
  not a claim of complete C++26 library support.
- [Windows x64, initial run](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50615062433/job/156179876802):
  Qt 6.12.1, MSVC 19.52.37032.0 and CMake 4.5.0. C++23 passed 2/2 and QML
  lint. CMake 4.5.0 failed to map the C++26 language mode during configure.
  The Windows workflow now selects the official CMake 4.5.2 release, whose
  [MSVC compiler module](https://github.com/Kitware/CMake/blob/v4.5.2/Modules/Compiler/MSVC-CXX.cmake)
  handles this compiler version. In the [4.5.2 rerun](https://github.com/thecompez/ai-for-modern-cpp/actions/runs/50615313788/job/156180664324), both C++23 and C++26 passed 2/2 runtime tests and QML lint. The earlier failure was the CMake/MSVC language-mode integration, not Qt.
