# C++26 standard library boundary

The same named module, implementation logic, and consumer are built in both
profiles. Only the module implementation's standard-library access changes.
The build selects one mode explicitly; it never silently lowers the language
standard. Do not define or impersonate the reserved module `std`.

On a qualified host, pass the exact compiler and request the native import:

```sh
cmake -S . -B out/host-import -G Ninja -DAIMCPP_PROBE_IMPORT_STD=ON
cmake --build out/host-import
ctest --test-dir out/host-import --output-on-failure --no-tests=error
```

For the Android compatibility profile, use the qualified CMake 4.4.5 binary
and the official NDK r30. Set `ANDROID_NDK_ROOT` to that installation:

```sh
cmake -S . -B out/android-arm64 -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_ROOT/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-28 -DANDROID_STL=c++_static \
  -DAIMCPP_PROBE_IMPORT_STD=OFF
cmake --build out/android-arm64
```

The Android flag applies to this implementation target, not the public module
interface or domain logic. Keep build directories and BMIs separate per
target, compiler, and profile. Do not change Bionic headers or disable
Fortify to make a standard-library module appear available.

The blocker for Android `import std;` is independent of the success of this
profile. Track [NDK issue 2119](https://github.com/android/ndk/issues/2119);
requalify with the NDK's own target manifest, BMI, and device/simulator runtime
before enabling it in the Android profile.
