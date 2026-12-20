# Import-first C++ project starter

Copy this directory into a newly named project, then replace the demo target
and module identities with the product's approved names. This C++26 baseline
uses CMake 4.5+, Ninja, `import std;`, and a named project module. It needs no
Qt, third-party library, experimental switch, or policy checkout to build.

```sh
cmake -S . -B out/native -G Ninja -DCMAKE_CXX_COMPILER=/path/to/c++
cmake --build out/native --parallel 3
ctest --test-dir out/native --output-on-failure --no-tests=error
```

Open `CMakeLists.txt` in Qt Creator with a CMake 4.5+ / Ninja kit. On macOS
the starter checks for the installed libc++ manifest next to the chosen LLVM,
before CMake enables C++. An explicit toolchain or manifest is not replaced.
If nothing is selected, the starter can choose the Apple Silicon Homebrew
LLVM installation; other installations should be selected with their kit.

For cross builds, select the official SDK toolchain. If discovery fails, pass
only that SDK's original manifest with `CMAKE_CXX_STDLIB_MODULES_JSON`.
Android requires the explicit NDK target manifest to prevent accidental
selection of the build host's GNU STL. With stock r30 and no target manifest,
configuration stops with a clear error. A successful cross build without a
device/emulator is link evidence only.
Inspect the [qualification matrix](../../docs/agent/STDLIB_MODULE_QUALIFICATION.md)
and [project baseline](../../docs/agent/PROJECT_CMAKE_BASELINE.md) before
claiming support. C++26 is the default and required for new projects. Verify reflection and
any new library facilities separately in the [C++26 platform matrix](../../docs/agent/CXX26_PLATFORM_QUALIFICATION.md).

## Browser smoke check

The standalone import-first launcher requires Emscripten **7.0.5 or newer**.
7.0.5 was verified in both Node and Chrome; verify each newer toolchain before
claiming support. This is not a floor for prebuilt Qt/Wasm packages: use
their matching Emscripten release, or qualify a compatible Qt build first.

An Emscripten configure copies `browser-smoke.html` next to the output
`starter.js` and `starter.wasm`. From that build directory, start the SDK's
local server and visit the page in a browser:

```sh
emrun --hostname 127.0.0.1 --port 8000 --no-browser browser-smoke.html
```

Open `http://127.0.0.1:8000/browser-smoke.html`. Success displays
`[1, 2, 3, 4, 5]` with `data-result="pass"`. Serve the Wasm file with
`Content-Type: application/wasm`; opening the local HTML as `file://` is not
an equivalent test. Stop the local server when finished.

## iOS ARM64 with upstream LLVM

On an Apple Silicon Mac with Xcode 27.3 selected, install Homebrew LLVM, CMake
4.5.1 or later, and Ninja. From this starter directory:

```sh
cmake --preset ios-simulator
cmake --build --preset ios-simulator
```

Use `ios-device` in both commands for the device build. The presets select the
Apple SDK and keep separate build and BMI directories. The project locates
Homebrew's compiler, scanner, and standard-library module manifest from the same
installation. No manually supplied manifest or experimental CMake option is
needed. These presets do not sign a physical-device deployment or qualify Qt.
See the [qualified toolchain matrix](../../docs/agent/CXX26_PLATFORM_QUALIFICATION.md).
