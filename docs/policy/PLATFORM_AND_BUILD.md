# Canonical Policy — Platform And Build

## 12. Platform Boundary Rules

- **PLT-001** — Platform macros MAY appear only at platform boundaries.
- **PLT-002** — Business and domain logic MUST NOT contain scattered platform
  conditionals.
- **PLT-003** — Each supported platform SHOULD have a separate implementation
  unit behind a stable module declaration. Apply the same boundary to
  CPU variants, graphics APIs, storage engines, networking and hardware.
  Isolate native resource management and capability detection. Test each
  backend independently against the same semantics, errors and lifetime
  contract. Select at build time for fixed targets or dispatch at runtime
  for variable capabilities. Prefer a tested portable fallback. Introduce
  dependency inversion, virtual calls and conditional compilation only
  where they address actual variation (ARC-002, PERF-037).
- **PLT-004** — OS handles and C APIs MUST be wrapped behind small RAII-safe
  adapters.
- **PLT-005** — Unsupported platforms MUST fail explicitly, not silently select
  unrelated behavior.

### Application Icon And Branding Rules

- **APP-001** — Product names, canonical marks, platform compositions, and
  in-application brand marks MUST come from human-approved sources. Agents MUST
  NOT invent, redraw, recolor, crop, plate, or mask branding without explicit
  authorization.
- **APP-002** — Canonical source artwork, Apple-specific compositions, non-Apple
  compositions, generated platform artifacts, and in-application marks MUST have
  explicit ownership and MUST NOT be treated as one interchangeable bitmap.
- **APP-003** — Native icon resources MUST remain at explicit platform and
  packaging boundaries. CMake, manifests, resource scripts, asset catalogs,
  desktop entries, and installers MUST reference them target-locally and must not
  leak packaging concerns into domain or application modules. Before generating
  or replacing assets, agents MUST consult current official platform, SDK,
  browser and distribution-channel requirements for the selected support matrix.
  Record source URLs, review date, actual SDK/tool versions, minimum and current
  supported OS/browser versions, package model and required appearance/surface
  variants. Recheck on relevant SDK, OS, packaging or store-policy changes;
  distinguish released requirements, recommendations and previews. A pinned
  engineering authority does not freeze external platform specifications.
- **APP-004** — Apple icon assets MUST use the selected Apple asset-catalog,
  layered-icon, or bundle-resource workflow without unintended double masking,
  duplicate plates, or hand-edited generated project files. Where supported by
  the selected toolchain, modern iOS/iPadOS/macOS icons MUST use a native
  layered Icon Composer workflow with system-rendered material and appearance
  variants. Verify actual compiled bundle output and older deployment targets;
  do not claim native Liquid Glass from flattened images, loose SVG layers or
  an uncompiled icon project. Do not invent proprietary asset schemas or bake
  system material effects into layers intended for native rendering.
- **APP-005** — Android launcher icons MUST use adaptive foreground/background
  layers when supported. Critical content MUST remain inside the platform safe
  zone, the foreground MUST NOT contain a pre-applied launcher mask or shadow,
  and themed/monochrome support MUST be supplied when claimed. Provide an
  approved dedicated monochrome layer for supported themed launchers; automatic
  OS tinting is not evidence of authored support. Check API/resource qualifiers,
  legacy densities, launcher shapes, and separately requested notification and
  store assets against their own contracts.
- **APP-006** — Windows and Linux deliverables MUST use their native artifact
  families: a multi-representation Windows icon or package asset set, and a
  stable Linux icon name whose hicolor installation matches its desktop entry.
  For Windows package models, validate applicable scale, target-size, unplated
  and theme variants and manifest resolution. For Linux, reconcile package ID,
  desktop entry, installed icon identity and Wayland app ID as applicable.
  Web/WASM/PWA deliverables MUST provide the applicable browser favicon, touch
  icon and manifest assets; distinguish any, maskable and monochrome purposes,
  verify actual safe-zone geometry and served resource resolution. A WASM build
  alone does not establish PWA installability.
- **APP-007** — A brand mark rendered inside the application MUST be treated as
  a UI asset with deliberate source size, opacity, scaling, contrast, and
  high-DPI behavior. Launcher or store artwork MUST NOT be reused blindly as a
  small interface glyph.
- **APP-008** — Icon generation MUST be deterministic, idempotent, and derived
  from immutable approved masters. Generated artifacts MUST NOT be hand-edited
  without updating the generator and verification contract.
- **APP-009** — Static verification MUST validate required dimensions, container
  representations, resource references, manifest/catalog metadata, alpha policy,
  and installed icon-name consistency for every enabled platform. Also verify
  actual decoded sizes, color profile where required, native package metadata,
  variant selection, safe zones, and deployed URLs/MIME types where applicable.
  Keep store artwork, notification glyphs and launcher assets separate.
- **APP-010** — Application icon work MUST be visually verified from the actual
  packaged product in representative system contexts and masks. Source images or
  generated file lists alone are not visual evidence.
- **APP-011** — Before changing approved artwork to address a stale appearance,
  agents MUST verify package bytes and resource references and rule out launcher,
  shell, installer, or previous-install caching.
- **APP-012** — Every requested icon surface MUST be reported separately as
  `PASS`, `FAIL`, or `NOT VERIFIED`. Missing SDKs, devices, package formats,
  stores, launchers, or desktop environments MUST NOT inherit success from
  another platform. Report source/generation checks, native compilation and
  package inspection, installed/rendered checks, and store validation as distinct
  evidence stages per platform, appearance and claimed distribution channel.
  Mark unavailable stages NOT VERIFIED; do not infer a release-ready result.

See `docs/agent/APP_ICONS_AND_BRANDING.md`.

See `docs/agent/PLATFORM_BOUNDARIES.md`.

---

## 13. Qt Quick UI Rules

These rules apply when a derived project requires a Qt graphical interface or
when `GUI-015` selects one for an otherwise unspecified user-facing interactive
application. They do not add Qt as a dependency of this executable knowledge
reference.

- **GUI-001** — New Qt graphical interfaces MUST use Qt 6, Qt Quick, QML, and
  Qt Quick Controls. Qt Widgets is not the default UI technology.
- **GUI-002** — New use of Qt Widgets is forbidden unless the user explicitly
  requests it or an existing compatibility boundary requires it; the exception
  MUST be documented.
- **GUI-003** — Domain and application behavior MUST remain in C++ modules and
  MUST NOT depend on QML or visual controls.
- **GUI-004** — QML MUST own presentation, layout, animation, and interaction;
  business rules, validation, persistence, and authoritative state MUST NOT be
  implemented in QML JavaScript.
- **GUI-005** — The QML/C++ boundary MUST expose a small presentation contract
  through typed properties, invokable operations, signals, and purpose-built
  models or view models.
- **GUI-006** — Qt meta-object or MOC compatibility headers MAY use `.hpp` only
  as an isolated adapter under `MOD-007`; they MUST NOT become domain headers.
- **GUI-007** — Before implementation, an agent MUST define user flows, screen
  states, reusable components, design tokens, and failure/empty/loading states.
- **GUI-008** — Layouts MUST be responsive and adaptive; hard-coded positioning
  for a single window size is forbidden unless the interface is intentionally
  fixed and that constraint is documented.
- **GUI-009** — Interactive controls MUST support keyboard navigation, visible
  focus, accessible names, and sufficient contrast.
- **GUI-010** — User-visible text MUST be translation-ready; colors, spacing,
  typography, and motion SHOULD come from reusable design tokens.
- **GUI-011** — Long-running work MUST NOT block the GUI thread; cancellation,
  progress, failure, and lifetime MUST be modeled explicitly.
- **GUI-012** — QML modules MUST be registered with `qt_add_qml_module` and
  targets MUST link only the required Qt Quick components.
- **GUI-013** — Qt UI changes MUST test C++ presentation behavior and SHOULD add
  QML interaction tests, linting, or smoke coverage where the toolchain permits.
- **GUI-014** — QObject parent ownership, QML engine ownership, and RAII
  ownership MUST be deliberate and MUST NOT produce ambiguous lifetime.
- **GUI-015** — For a user-facing interactive application, when the interface
  type is unspecified and the context does not clearly identify a CLI tool,
  service, library, daemon, or other headless product, an agent MUST NOT deliver
  a CLI-only application. The primary interface MUST use Qt 6, Qt Quick, QML,
  and Qt Quick Controls.
- **GUI-016** — A CLI MAY be provided as a secondary adapter for automation,
  testing, or headless use. It MUST depend on the same application and domain
  modules as the graphical interface and MUST NOT duplicate business logic or
  replace the required primary interface.
- **GUI-017** — A new or redesigned interface MUST define a product-specific
  visual and interaction direction grounded in the audience, primary tasks,
  information hierarchy, affordances, feedback, error prevention, and recovery.
  Agents MUST NOT reuse a generic repetitive screen recipe or copy reference
  visuals without adapting them to the product.
- **GUI-018** — New Qt Quick repositories MUST place QML and visual assets under
  a top-level `ui/` boundary. Pages, reusable components, theme tokens, and
  assets SHOULD use responsibility-based subdirectories when they exist; a
  top-level `qml/` dumping directory is not the preferred project structure.
- **GUI-019** — When a QML module contains files in extra directories, projects
  that support Qt policy `QTP0004` MUST select its `NEW` behavior before
  `qt_add_qml_module`. The policy check MUST remain compatible with the declared
  minimum Qt version. Missing generated `.qmltypes` after a failed CMake
  Generate step is a cascading symptom, not an independent root cause.
- **GUI-020** — Every project-owned header referenced by Qt-generated QML type
  registration code MUST be reachable through a target-local include directory.
  A `QML_ELEMENT` adapter stored under `src/presentation/` MUST add that
  directory to the QML target; agents MUST NOT edit generated
  `*_qmltyperegistrations.cpp` files or move adapters into the repository root
  merely to satisfy generated includes.
- **GUI-021** — A QObject exposed as a QML-creatable type MUST NOT be `final`.
  Qt's generated registration wrapper derives from such a type. A presentation
  adapter MAY be `final` only when QML does not construct it and its explicit
  registration and ownership strategy does not require subclassing.
- **GUI-022** — A requested or default Qt graphical deliverable MUST complete at
  least one clean Qt-enabled configure and full build before it is described as
  complete. The build MUST compile generated MOC, QML type-registration,
  resource, and QML cache sources and link the graphical executable. A core-only
  or GUI-disabled build is partial evidence and MUST NOT validate the GUI.
- **GUI-023** — Before implementing a screen, agents MUST define a layout
  contract: outer content bounds, columns, alignment lines, margins, gutters,
  spacing scale, repeated-control metrics, minimum and maximum content widths,
  and each region's grow, shrink, wrap, or overflow behavior. Coincidental
  alignment from unrelated hard-coded values is not acceptable.
- **GUI-024** — Repeated controls and parallel regions MUST preserve deliberate
  edge, center, baseline, size, and gap relationships. Header actions, content
  edges, grids, displays, footers, and adjacent panels MUST share documented
  alignment anchors or have an explicit reason not to.
- **GUI-025** — Responsive design MUST define compact, standard, and wide
  compositions. Expanding a window MUST NOT merely stretch containers while
  leaving task controls pinned to one edge, producing accidental dead space, or
  separating related content. Use bounded task widths, centering, reflow, or
  deliberate redistribution according to the product hierarchy.
- **GUI-026** — A graphical deliverable MUST pass a visual-detail review from
  rendered screenshots at representative minimum, standard, and wide sizes and
  in relevant appearance and content states. The review MUST inspect clipping,
  overlap, truncation, alignment, baselines, spacing rhythm, optical centering,
  contrast, focus, hit targets, and unintended empty space. Code inspection or
  successful compilation alone cannot justify a polished or final UI claim.
- **GUI-027** — Every QML type, property, signal, method, enum, attached
  property, and import MUST exist on the exact instantiated type in the
  project's declared minimum Qt version. Agents MUST NOT infer API availability
  from a visually similar type or from a newer Qt release. The complete QML
  module MUST pass `qmllint` and runtime component creation before delivery.
- **GUI-028** — A Qt Quick Controls styling strategy MUST be explicit and
  consistent. A project that replaces `background`, `contentItem`, `indicator`,
  delegates, or popups MUST select a customizable style such as Basic, Fusion,
  Imagine, Material, or Universal before any Controls QML is loaded. A project
  that intentionally uses a native style MUST keep to that style's supported
  customization surface. Platform-default style selection is not an acceptable
  hidden dependency for custom controls.
- **GUI-029** — QML geometry MUST have one acyclic ownership direction.
  `implicitWidth` or `implicitHeight` MUST NOT depend on a parent viewport's
  available size when that viewport derives its own implicit or content size
  from the child. Scrollable editors, popups, delegates, and layouts MUST define
  which object owns viewport size and which owns content size, and runtime
  binding-loop warnings are release-blocking defects.
- **GUI-030** — Control geometry MUST be content-safe. Primary and destructive
  action labels MUST remain fully readable in the reference locale; translated
  text MUST reflow, grow, or use an explicitly reviewed alternate label rather
  than accidental elision. Popup delegates, bilingual or RTL rows, icons,
  indicators, focus rings, and hit targets MUST remain contained and aligned at
  supported sizes. Fixed widths require evidence against realistic longest
  content.
- **GUI-031** — Typography MUST be portable and intentional. A font family MAY
  be named only when it is bundled with a documented license or verified on
  every supported platform with a fallback. Otherwise use Qt/system-resolved
  fonts and style hints. Missing-font substitutions, inconsistent metrics, and
  avoidable font-alias warnings MUST be fixed before delivery.
- **GUI-032** — Qt UI verification MUST be warning-clean for project-owned QML.
  Strict QML lint and a deterministic runtime smoke or interaction test MUST
  fail on component-load errors, unsupported control customization, binding
  loops, invalid properties, missing project fonts, and other project-caused Qt
  warnings. The smoke path MUST reach an explicit ready state and exercise the
  primary flow; merely starting the event loop for a fixed delay is
  insufficient.
- **GUI-033** — Generated Qt Quick projects MUST give every project QML source
  a deterministic `QT_RESOURCE_ALIAS` before `qt_add_qml_module`. The preferred
  shape is a source-relative `ui/...` path whose alias removes only the
  architectural `ui/` boundary while preserving logical directories such as
  `pages/`, `components/`, and `theme/`. `Main.qml` MUST remain at the QML
  module resource root so `loadFromModule(uri, "Main")` resolves it.

See `docs/agent/QT_QUICK_UI.md`.

---

## 14. CMake And Toolchain Rules

Primary path for newly generated projects:

```text
qualified compiler + standard library + target SDK
CMake 4.5+ and qualified Ninja
C++26 required; qualify reflection and individual library features
project-owned C++ modules
import std;
```

The repository's historical header-based proof has its own toolchain floor.

- **BLD-001** — Use target-based modern CMake.
- **BLD-002** — New module interfaces MUST be declared through
  `target_sources(... FILE_SET CXX_MODULES ...)`.
- **BLD-003** — Use target-local compile features, definitions, include paths,
  and options; do not mutate global compiler flags casually. A new C++26
  project MUST establish its project-wide default before creating targets with
  `CMAKE_CXX_STANDARD 26`, `CMAKE_CXX_STANDARD_REQUIRED ON`, and
  `CMAKE_CXX_EXTENSIONS OFF`. Reusable libraries MUST additionally publish
  their actual minimum language requirement through `target_compile_features`
  with the appropriate visibility (normally `PUBLIC` for an exported API).
  Do not replace target usage requirements with directory-wide flags or assume
  the project default alone documents a reusable library's consumer contract.
- **BLD-004** — `CXX_SCAN_FOR_MODULES` MUST be enabled for targets that produce
  or consume project-owned modules. `CMAKE_CXX_MODULE_STD` is not part of the
  supported build path.
- **BLD-005** — Use native CMake 4.5+ standard-library module discovery for
  qualified import builds: enable target module scanning, select the verified
  Ninja generator, and use normal module imports. Do not set the removed
  `CMAKE_CXX_MODULE_STD` switch, experimental UUID gate, or legacy
  `CMAKE_CXX_COMPILER_IMPORT_STD` capability variable. The portable header
  compatibility profile does not configure stdlib modules. A verified
  `CMAKE_CXX_STDLIB_MODULES_JSON` override MAY supply valid vendor-installed
  metadata if discovery fails; never fabricate or rewrite that metadata.
- **BLD-006** — Compiler, CMake, generator, selected language standard, and
  project-module dependency scanning form one compatibility unit and MUST be
  diagnosed together.
- **BLD-007** — Unsupported toolchains MUST fail at configure time with the
  observed values and a useful remediation direction.
- **BLD-008** — Agents MUST NOT silently downgrade the language standard or
  project-owned module architecture to obtain a green build. Minimal
  standard headers in a global module fragment are the supported portability
  path when stdlib imports are not qualified; this does not undo application
  modules or silently switch the selected project mode.
- **BLD-009** — Import-std UUID gates, vendor metadata repair, and automatic
  header/import mode switches are forbidden. A generated project MUST ship
  a runnable import-std source path, CMake configuration, test and target
  evidence. Report failed and unrun targets; do not emit an implicit fallback.
- **BLD-010** — Qualify `import std;` with CMake 4.5+, a supported Ninja
  generator, and configure, clean/build, incremental/build, parallel/build,
  link and runtime evidence. Record the exact compiler, STL, SDK/sysroot,
  target, architecture, deployment minimum, CMake, generator version,
  configuration and language mode. A version, metadata file or feature macro
  alone is not proof. Keep BMIs and dependency scan artifacts in separate
  build trees across those inputs; never copy or share them across incompatible
  tuples. CMake 3.30+ with Ninja remains valid for the header-based
  application-module path.
- **BLD-011** — Header-based compatibility builds MUST NOT inspect standard-library
  module metadata. A verified CMake 4.5+ import-std project MAY provide the
  compiler's valid metadata path if discovery fails; it MUST NOT rewrite
  vendor-supplied metadata.
- **BLD-012** — A newer compiler major version is not automatically supported.
  Each compiler/CMake/generator combination MUST pass configure, build, and
  tests before becoming a supported project-module toolchain.
- **BLD-013** — Each project MUST choose one deterministic standard-library
  strategy. New projects use the CMake 4.5+ import-first starter. If a required
  target cannot qualify, document the blocker and obtain an explicit decision
  before delivering a header-based compatibility profile. Do not silently
  switch source modes or claim an untested target is supported.
- **BLD-014** — Generated Qt Quick/C++ projects MUST begin from
  `docs/agent/PROJECT_CMAKE_BASELINE.md`. The baseline MUST register `.cppm`
  files through `FILE_SET CXX_MODULES`, enable target-local module scanning,
  follow the import-first strategy, guard required Qt policies, and expose nested
  presentation headers to generated QML registration code.
- **BLD-015** — Generated Qt Quick projects MUST copy and run the baseline's
  deterministic presentation preflight against every project-owned QML
  registration header. A `QML_ELEMENT` type declared `final` MUST fail during
  configure with a causal diagnostic. The preflight supplements and MUST NOT
  replace the full Qt build required by `GUI-022`.
- **BLD-016** — Generated Qt Quick projects that customize Controls MUST select
  one supported customizable style in the composition root before loading QML,
  and MUST use that same effective style for application runs, QML tests, lint
  setup, screenshots, and smoke verification. The selected style and minimum Qt
  version are build-and-test inputs, not undocumented workstation defaults.
- **BLD-017** — Generated Qt Quick projects MUST place QML module artifacts and
  runtime executables under distinct configured output roots. A normal
  executable target and QML URI with the same approved name MUST remain valid.
  Strict QML lint MUST import the actual configured QML output root and use
  only options supported by the declared minimum Qt version.

- **BLD-018** — Pre-Safety MUST be opt-in and target-local. Copy the pinned
  `cmake/AimcppPreSafety.cmake` module and apply it explicitly to relevant
  project-owned targets after declaration; preserve the selected C++ standard.
- **BLD-019** — Required capabilities MUST fail configuration when unsupported;
  explicitly permitted degradation MUST identify each unavailable check.
  Test compiler/STL selection, module compatibility and final linking.
- **BLD-020** — Distributable libraries/SDKs MUST export relocatable,
  target-scoped package metadata and install only intentional public headers,
  module interface sources/metadata and required artifacts. Declare dependency,
  linkage, runtime and compiler/STL constraints. Do not assume BMIs are
  portable across compilers, versions or flags; support consumer-side module
  builds where qualified. Verify install/find_package and independent consumers
  for every advertised interface; test static/shared variants only when claimed.
  Use distinct targets or package variants for incompatible interface modes.
- **BLD-021** — Register intentional project-owned headers with target-local
  `FILE_SET HEADERS` (appropriate PUBLIC, INTERFACE or PRIVATE scope and
  explicit base directories); install/export public sets with their owning
  target. Register module interfaces through CXX_MODULES separately. Do not
  create empty include trees, public headers, or dummy targets for IDE display.
  Organize real sources by architectural responsibility and use source groups
  only for presentation where supported. Verify the installed public surface.
- **BLD-022** — Prefer documented upstream/package-manager CMake targets for
  external dependencies, with explicit versions, components and visibility.
  Do not compile dependency implementation headers (e.g. boost/json/src.hpp)
  or upstream source copies repeatedly into consumer targets. A supported
  upstream source-integration method is a first-class choice when it simplifies
  reproducibility or avoids incompatible prebuilt binaries. Compile it once
  per compatible build configuration in a dedicated dependency target; verify
  configuration, licensing, ODR and installed dependency resolution. Prefer
  compatible upstream targets, not merely discoverable binaries. Never silently
  substitute a fabricated package; distinguish test fixtures from qualification.
- **BLD-023** — Treat CMake-generated synthetic module/BMI targets (including
  names containing @synth_) as build-system implementation details, not project
  architecture. Diagnose actual target usage, compile settings, module graph
  and IDE model before making changes. Do not rename or edit generated targets,
  disable module scanning, change standard-library strategy, or duplicate source
  ownership merely to hide IDE entries. Use supported IDE grouping/filtering
  when available; record display limitations separately from build correctness.
- **BLD-024** — Select an explicit dependency provisioning strategy per external
  dependency: compatible installed package, upstream source integration, or
  package manager. Prefer the simplest qualified strategy for actual requirements;
  never remove a necessary dependency or introduce a package manager solely to
  mask an ABI mismatch. Record versions, provenance, linkage and chosen mode.
- **BLD-025** — For source integration, use the supported upstream build or
  implementation entry point in a dedicated target, compiled by the active
  toolchain with compatible architecture, runtime, ABI and configuration.
  Share the target across consumers; do not attach its declarations to project
  named modules. Preserve license notices and avoid duplicate implementations
  in a linkage unit. Verify installed static/shared dependency closure; do not
  export build-only headers or machine-specific paths. Pin fetched sources and
  integrity checks; network access must be explicit, never a silent fallback.
- **BLD-026** — For external compiled C++ packages, qualify representative
  non-inline symbols with executable compile/link probes using the active
  compiler, STL, target architecture, ABI flags and advertised configuration.
  Reject incompatible packages early with actionable diagnostics. Do not assume
  find_package, header compilation or matching architecture proves ABI safety.
  Use toolchain-specific prefixes/cache identities where needed; never mutate
  global system libraries or silently switch dependency providers.

- **BLD-027** — Named modules, partitions, translation units, CMake targets and
  installed/linkable artifacts represent different boundaries. Do not create a
  library mechanically for each class, function, source file, named module or
  partition. Prefer the smallest set of cohesive owning artifact targets that
  satisfies real consumer and delivery requirements. A reusable subsystem,
  framework, domain library or product core MAY contain many separately owned
  C++ modules in one `FILE_SET CXX_MODULES`-based target. Application-private
  modules MAY compile directly into an executable. Keep the `.cppm`/`.cpp`
  ownership and explicit import graph; archive consolidation MUST NOT merge
  translation units or change C++ module identity.
- **BLD-028** — Choose separate concrete targets only for an evidenced boundary:
  independent consumers, optional platform or dependency closure, materially
  different compile/ABI requirements, installed SDK/contracts, independently
  built or loaded plugins/workers, or measured build/packaging needs. Record
  that reason. Do not introduce redundant archive, object or interface targets
  for visual grouping. Object and interface targets are appropriate for real
  object reuse or usage requirements; aliases do not create binary artifacts.
  Preserve module visibility, target-local dependencies, platform isolation,
  SDK/export surfaces, runtime trust boundaries and independent plugin
  delivery when consolidating. Re-evaluate dependency cycles and excessive
  transitive linkage rather than masking them by creating a blanket target.
- **BLD-029** — Treat target/artifact topology changes as build architecture
  changes, not automatic performance optimizations. Compare the same source,
  compiler/STL/SDK, configuration, optimization/link/strip settings and build
  parallelism. Measure clean, implementation-only incremental, interface-change
  incremental and no-op builds, compile/archive/link stages, peak memory,
  artifact count, aggregate build storage, final executable/library section and
  packaged size. Verify independent consumers, import visibility, symbol and
  runtime closure, installation and tests as applicable. Distinguish compiler
  BMIs from object files and archives. Do not claim smaller final binaries,
  faster compilation or runtime based on archive count alone. Record unmeasured
  results as NOT VERIFIED.

Do not use `std::views::enumerate` in portable examples unless the active
standard library has been verified to provide it.

See `docs/agent/CMAKE_AND_TOOLCHAINS.md`.

---
