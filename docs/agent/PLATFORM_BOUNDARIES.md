# Platform Boundaries

Use this guide when adding macOS, Windows, Linux, FreeBSD, or other OS-specific
behavior. Canonical rules: `PLT-*`, `ARC-*`, and `RES-*`.

## Preferred Layout

```text
src/project/
  project_platform.cppm
  project_platform_macos.cpp
  project_platform_windows.cpp
  project_platform_linux.cpp
  project_platform_freebsd.cpp
```

The module interface expresses stable project concepts. Each implementation
unit translates those concepts to one platform.

## Backend contracts (PLT-003)

Keep vendor types in implementation units. Specify results, errors,
ownership, ordering, cancellation, concurrency and capability limits in
domain terms. Run the same conformance cases against each backend, including
unsupported features, partial failure and cleanup. Examples include database
transaction visibility, network partial writes and graphics device loss.
A fallback must meet the contract, including durability and precision.

For one fixed target select an implementation at build time. For a variable
host probe actual capabilities before dispatch, inject the chosen dependency
at composition when useful and keep dispatch outside inner loops. A factory
or value adapter often suffices. Avoid parallel class hierarchies, virtual
calls and per-operation platform branches without a concrete need.
Test the portable path with optional capabilities disabled and verify
specialized paths only on compatible targets.

## Macro Placement

Allowed at a platform boundary:

```cpp
#if defined(__APPLE__)
#if defined(_WIN32)
#if defined(__linux__)
#if defined(__FreeBSD__)
```

Not allowed across domain algorithms, public value types, or application use
cases.

## Native Resources

Wrap handles, descriptors, and C APIs behind RAII types. Export project-owned
types rather than exposing platform headers or raw native handles through the
main domain API.

## ISA-Specific Code And Assembly

Apply FEAT-017, PERF-018 and PERF-037 ([CPU dispatch](performance/CPU_DISPATCH.md)): prefer portable C++, compiler vectorization,
standard facilities and intrinsics before assembly. Isolate necessary
architecture/compiler-specific code in implementation units, with feature
dispatch, verified ABI/clobbers, a supported fallback and tests. See
[LANGUAGE_AND_SYSTEM_BOUNDARIES.md](LANGUAGE_AND_SYSTEM_BOUNDARIES.md).

## Unsupported Platforms

Fail explicitly during configuration or at a deliberate factory boundary.
Never return a plausible but incorrect default path, permission, or capability.

## Application Icons And Native Packaging

Application icons are native packaging resources even when the product uses Qt
Quick. Read [`APP_ICONS_AND_BRANDING.md`](APP_ICONS_AND_BRANDING.md) whenever a
task creates, replaces, packages, or verifies an app icon or launcher icon.

- Keep platform icon files and metadata behind target-local CMake, manifest,
  resource-script, asset-catalog, desktop-entry, or installer boundaries.
- Do not expose `.ico`, `.icns`, Android resources, Apple catalogs, or Linux
  hicolor paths through domain or application APIs.
- Keep the in-application mark in the UI asset boundary; it is not a native
  packaging resource merely because it shares the same visual identity.
- Report packaging and rendered verification separately for every claimed
  platform.

## Platform Change Checklist

- Stable declaration remains platform-neutral.
- New implementation unit is registered conditionally in CMake.
- Native resource ownership is deterministic.
- Failure mapping is explicit.
- Tests cover platform-neutral behavior and platform behavior where runnable.
- CI coverage or a stated unverified limitation exists for the platform.
