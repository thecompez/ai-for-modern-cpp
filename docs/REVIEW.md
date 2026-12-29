# Rule-Driven Review Contract

Review the requested behavior, the final diff, and the verification evidence.
Cite stable rule identifiers from `AGENTS.md` for actionable findings.

## Review Priority

1. Correctness and lost behavior.
2. Safety, ownership, lifetime, and error handling.
3. Architecture and module boundaries.
4. Build, test, and knowledge-contract evidence.
5. Maintainability and documentation.
6. Style only when it violates an explicit repository rule.

## Scope And Discovery

- [ ] `INI-001`: New product or project creation began only after the human
  approved an unambiguous project name.
- [ ] `INI-002`: No files or technical identities were created while the name
  was unresolved.
- [ ] `INI-003`: Named requests and established repositories were not blocked
  by a redundant question, and placeholders were not treated as approval.
- [ ] `INI-004`: External use of this repository records the exact revision and
  routed guides actually read.
- [ ] `SCP-001`: The owning subsystem and existing behavior were inspected.
- [ ] `SCP-002`: Unrelated human changes were preserved.
- [ ] `SCP-003`: The diff is the smallest coherent complete change.
- [ ] `SCP-004`: No unrelated API rename, dependency, rewrite, or formatting churn exists.
- [ ] `EFF-001`: Routine scoped work used the single-agent default.
- [ ] `EFF-002`: Any delegation was genuinely independent and justified.
- [ ] `EFF-004`: External research was used only when current external facts were required.
- [ ] `EFF-005`: Discovery and reading were targeted rather than repetitive.
- [ ] `EFF-007`: Discovery stopped once ownership, contract, and verification path were known.
- [ ] `EFF-009`: Compatible incremental build state was reused when appropriate.
- [ ] `PRF-001`–`PRF-010`: Active level declared, default NORMAL, explicit switches honored; mandatory rules and verification floors preserved; discovery, retry, package and stop limits enforced.
- [ ] `EFF-010`: Bounded work stopped at requested scope; authorized missions transitioned only while PRF permits.
- [ ] `EFF-011`/`EFF-012`: Native project tooling reused; no unapproved Python or unnecessary helpers; existing scripts migrated only within authorized scope.
- [ ] `EXE-009`/`EXE-010`: Actual product acceptance drove selection; support-only activity was not counted as phase completion; stalled work was reconciled once and not repeated across resumes.
- [ ] `EXE-001`: Bounded and continuous scopes were correctly distinguished.
- [ ] `EXE-002`: Canonical roadmap, protocol and checkpoint were reused without duplicate progress tracking.
- [ ] `EXE-003`: `execute`/`resume` reconciled Git and observed evidence without resetting completed work.
- [ ] `EXE-004`: Authorized continuous work transitioned only within PRF limits without routine confirmation.
- [ ] `EXE-005`: The checkpoint records actual evidence, ownership, blockers and exact next action.
- [ ] `EXE-006`: Recovery was bounded; blocked dependencies, verification and Git/security permissions were preserved.
- [ ] `EXE-007`: Mission termination had a genuine reason; recovery state was preserved where possible.
- [ ] `EXE-008`: Progress reports did not substitute for execution or claim unsupported background work.
- [ ] `RDM-001`: Intensity-appropriate roadmap/status, with no competing tracker.
- [ ] `RDM-002`: Stable IDs, state, scope changes, dependencies and acceptance evidence are recorded.
- [ ] `RDM-003`: When applicable, counts, bars, diagram, current work and blockers are readable without color and have a text fallback.
- [ ] `RDM-004`: Percentages use a declared denominator; partial/unverified/deferred work and release gates are represented honestly.
- [ ] `RDM-005`: Required records are updated at intensity-appropriate boundaries; derived status is honest and `status` remains read-only.
- [ ] `CHG-005`: Effective author/committer were checked before commit, actual metadata verified before push, and any published rewrite was explicitly authorized and leased.

## Architecture And Modules

- [ ] `ARC-001`: Each new behavior has a clear owner.
- [ ] `ARC-002`: Dependency direction remains stable and intentional.
- [ ] `ARC-007`: Repository layout exposes real responsibilities without empty
  layers or dumping grounds.
- [ ] `ARC-008`: Existing semantic rule owners and consumers were searched;
  canonical rules are reused, differences are explicit, and independent
  trust-boundary enforcement and parity tests are preserved.
- [ ] `MOD-001`: New internal production code uses modules.
- [ ] `MOD-002`: Exported declarations are in `.cppm`.
- [ ] `MOD-003`: Non-trivial implementation is in `.cpp`.
- [ ] `MOD-004`: No I/O, platform branch, or large algorithm leaked into an exported interface.
- [ ] `MOD-006`: No unjustified `.h` file was introduced.
- [ ] `MOD-009`: Project-owned internal boundaries remain `.cppm` modules.
- [ ] `MOD-015`–`MOD-018`: Public SDK/library headers are justified, isolated,
  self-contained and limited to the documented API; canonical entity ownership,
  ODR/ABI, interface parity and supported mixing have been reviewed.
- [ ] `MOD-019`–`MOD-024`: Internal modules import owning contracts or an
  explicit bridge; repeated public header inclusion is justified, attachment
  and dependency edges are reviewed, and performance claims are measured.
- [ ] `MOD-025`–`MOD-030`: Native ownership is preferred for new APIs;
  import-based versus independently textual headers are classified, owning
  implementation units are used, and source/type/ABI/toolchain guarantees
  are independently justified and verified. Existing contracts are preserved.
- [ ] `BLD-020` / `VER-019`: Installed-package consumers, supported interface
  modes and linkage variants are independently verified; no portable BMI or
  unverified backward-compatibility claim.
- [ ] `MOD-010`: New projects use the import-first starter; its CMake
  4.5+ `import std;` path has a runnable entry point and clean toolchain
  configure/build/test evidence.
- [ ] `MOD-011`: Standard headers in module units are in the global module
  fragment.
- [ ] `MOD-012`: Standard headers did not become an excuse for project-owned
  header fallback or a duplicate source tree.

## Persistence

- [ ] `DB-001`, `DB-002`, `DB-003`: Connection and physical naming are externally configured, versioned and centralized; domain contracts contain no SQL.
- [ ] `DB-004`, `DB-005`, `DB-006`: Mapping/composition is meaningful, reusable, value-bound and correctly quoted.
- [ ] `DB-007`, `DB-008`: Applied migrations remain unchanged; constraints, functions, triggers, references and transaction/replay semantics survive naming changes.
- [ ] `CST-009`: SQL and C++ enforce genuine invariants consistently; no unsupported lifetime count/revision/history cap, silent truncation or unsafe migration.
- [ ] `DB-009`, `DB-010`: Actual target and least privilege are verified; alternate naming and failure paths receive live integration evidence or explicit NOT VERIFIED status.

## Naming And API

- [ ] `NAM-001`: Module names are dotted, lowercase, and domain-oriented.
- [ ] `NAM-002`: Namespaces mirror module identities.
- [ ] `NAM-003`: Types, concepts, and enum enumerators use PascalCase except for lowercase exact-width aliases such as `u8`.
- [ ] `NAM-004`: Introduced/modified functions, parameters, variables and constants
  at all scopes use lowerCamelCase (subject to NAM-005); no semantic `k`
  prefix or imported naming style. Required external names remain intact.
  Existing compatible lint is used when available; manually check semantic
  prefixes and record limitations without unrelated rename churn.
- [ ] `NAM-005`: Private/protected non-static data members use `m_`.
- [ ] `NAM-006`: Project-owned data members do not use a trailing underscore.
- [ ] `NAM-009`: Multiword names preserve lowerCamelCase/PascalCase boundaries.
- [ ] `SYN-001`: Choose conventional, explicit trailing, or deduced results for
  concrete readability or semantic reasons. Check lifetime, type, lookup and ABI.
- [ ] `SYN-002`: Variables and members have deliberate initial state.
- [ ] `GOV-001`–`GOV-010`: authority, tool limits, exceptions, context, handoffs, policy revision, evidence and evaluation are independently reviewed.
- [ ] `FEAT-021`–`FEAT-025`: concurrency, PMR, numeric views, reflection and ABI contracts are verified where applicable.
- [ ] `TST-011`: independent oracle, deterministic seeds, bounded negative/fuzz/mutation coverage where relevant.
- [ ] `SYN-004`: Scoped PascalCase enums preserve underlying type, identity and reserved ranges. Verify justified interop, unknown input, shift bounds, disjoint bits and typed flag operations.
- [ ] `SYN-005`: Null pointers use `nullptr`.
- [ ] `SYN-006`: No C-style cast was introduced.
- [ ] `SYN-008`: Mandatory error/query results are annotated; optional
  side-effect outputs are not marked mechanically; intentional discards are
  explicitly safe and do not suppress required error checks.
- [ ] `ATTR-001`–`ATTR-014`: Every attribute has a valid target, meaningful
  contract, compiler/language support and safe fallback when required.
  Consult `docs/agent/ATTRIBUTES.md` for standard and vendor attributes.
- [ ] `ATTR-003`: No unchecked mandatory results are discarded; documented
  exceptions follow Core Guidelines ES.48 and pass review.
- [ ] `ATTR-008`/`ATTR-009`/`ATTR-010`: Optimization/ABI effects are measured
  and assumptions are proved, never fabricated.
- [ ] `SYN-015`: Control-flow bodies use braces except the narrow compact guard.
- [ ] `SYN-016`: Class layout presents its contract before private state without
  sacrificing initialization, resource shutdown or ABI.
- [ ] `SYN-018`: Constructor initialization follows member declaration order.
- [ ] `SYN-019`: Stored/asynchronous lambda captures have valid lifetimes.
- [ ] `SYN-023`: Ordinary formatted console output uses `std::print` or
  `std::println`.
- [ ] `API-001`: Exported APIs have English Doxygen contracts.
- [ ] `API-002`: Ownership, lifetime, optionality, and failure are explicit.
- [ ] `API-005`: Public templates use meaningful constraints where required.
- [ ] `API-009`: Checked strong-value construction, meaningful concepts,
  invariant-preserving special members and negative type/value tests are
  appropriate; runtime checks are not replaced by compile-time constraints.

## Structured Source Layout

- [ ] `SYN-017`, `SYN-025`, `SYN-033` — Check alias provenance, local alignment, literal type and case, octet width, table rows, byte order, extent and minimal guard scope.
- [ ] `CST-003`, `CST-008`, `MDL-006` — Derive dependent values, separate operational policy and verify static relationships and runtime inputs.
- [ ] `SYN-024`: One blank line separates independent declarations and logical groups; documentation remains attached.
- [ ] `SYN-025`: Horizontal spacing is conventional; no compressed aliases or multiple statements on one line.
- [ ] `SYN-026`: Short simple enums stay compact. Multiline enums use Allman braces, grouped columns, one entry per line and trailing commas. Nonempty classes, structs and function bodies are multiline; public parameters and long declarations are readable; short aliases, nested template lists, signatures, calls, captures, constraints and small initializers stay compact.
- [ ] `SYN-027`: Global fragment, includes, module, imports and namespace are visually separated without altering dependency order.
- [ ] `SYN-028`: English Doxygen accurately describes public contracts and stays attached; file metadata is factual.
- [ ] `SYN-029`: Four spaces, no indentation tabs or trailing whitespace, Allman class, struct and function braces and sensible wrapping.
- [ ] `SYN-013`: Namespace directives are scoped and justified in implementation-only units; no namespace-scope directives in headers/interfaces, no broad std/vendor directives, and lookup/ADL/ownership/API semantics are preserved.
- [ ] `SYN-030`: Formatter and supplemental layout gate passed or limitations are explicitly recorded; semantic documentation is reviewed.
- [ ] `SYN-034`: Arithmetic variables are not initialized with bare numeric literals through `auto`; explicit types reflect domain range, signedness and units.
- [ ] `SYN-031`–`SYN-032`: Declaration-only file blocks use aligned `/*! ... */` Doxygen; .cpp files have no boilerplate file blocks or newly added standalone SPDX comments. Required notices are preserved, metadata is factual, @license is configured, and canonical public declarations have meaningful contracts.
- [ ] `BLD-021`: Actual headers are registered with proper visibility.
- [ ] `BLD-022`: Dependencies use qualified targets or justified isolated integration.
- [ ] `BLD-023`: Synthetic targets are untouched; any IDE limitations are reported.
- [ ] `BLD-024`–`BLD-026` / `VER-021`: Dependency strategy is explicit; source integration is isolated and compatible, or binary ABI probes pass; installed closure and negative cases are verified as applicable.
- [ ] `BLD-027`–`BLD-029`: Artifact topology follows real cohesive consumer or deployment boundaries, not named-module/file count; independent SDK/plugin/platform boundaries and module visibility remain intact. Compare actual clean, incremental, no-op, archive/link, memory and binary/package metrics; unmeasured claims are marked NOT VERIFIED.
- [ ] `VER-020`: Required documentation/format/package checks executed or explicitly not verified; legal metadata and parser/IDE limitations are reported.

See [SOURCE_LAYOUT.md](agent/SOURCE_LAYOUT.md).

## Modern Data Modeling (MDL-001–MDL-008)

Consult [DATA_MODELING.md](agent/DATA_MODELING.md).
- [ ] `MDL-001`: Passive aggregates and encapsulated invariant-bearing types
  are distinguished; constructors and finality have a purpose.
- [ ] `MDL-002`: Defaults are meaningful; designated initialization is in
  declaration order; required state is validated rather than silently invented.
- [ ] `MDL-003`: Composition follows invariants and lifecycle, not member count;
  state transitions and snapshots respect synchronization; absence, alternatives and errors
  use appropriate types; compatibility sentinels are confined to boundaries.
- [ ] `MDL-004`: Semantic types, width, signedness and checked construction
  follow the actual domain/format contract.
- [ ] `MDL-005`: Borrowed-storage lifetime, teardown order and actual copy/move
  contracts are justified; keep Rule of Zero when it fits.
- [ ] `MDL-006`: Traits/concepts/assertions enforce real contracts; constant
  metadata and runtime input are separately validated.
- [ ] `MDL-007`: Layout and ABI claims have target/workload evidence; PImpl is
  justified and verified at its consumer boundary; object bytes and
  pointers are not used as portable serialization.
- [ ] `MDL-008`: Reflection is feature-gated; relevant positive and negative
  verification is recorded without overstating coverage.

## C++20+ Safety And Feature Gates

- [ ] `SAFE-001`–`SAFE-004`: Non-owning views have live backing storage,
  indices/extents are checked and overflow/narrowing is prevented **before**
  allocation or indexing; parsing enforces complete valid input.
- [ ] `SAFE-005`–`SAFE-008`: Failure propagation, joining/cancellation,
  suspended coroutine references and C API adoption are sound and explicit.
- [ ] `SAFE-009`–`SAFE-012`: Formats treat hostile text as data; credentials
  are redacted; contracts/hardening are not trusted for authorization or
  error recovery; filesystem handling is race/traversal aware.
- [ ] `SAFE-013`: Required negative tests and available sanitizer evidence
  have been collected, or unavailable layers are reported `NOT VERIFIED`.
- [ ] `SAFE-014`: Reserved capacity was not used as the live size. Elements
  are constructed before indexing; `reserve`/`resize`/insertion match intent.
- [ ] `SAFE-015`: Iterator, reference, pointer and view validity is traced
  across growth, erasure, rehash, move and relevant Qt detach operations.
- [ ] `SAFE-016`–`SAFE-018`: Reads have valid initialized objects, types and
  lifetimes; overflow, division, shift and pointer preconditions are checked;
  no empty/end/null/disengaged accesses or missing value returns occur.
- [ ] `SAFE-019`: Concurrent shared state uses correct synchronization or
  confinement; Qt thread affinity is not mistaken for C++ data-race safety.
- [ ] `SAFE-020`: Suspected UB is precisely classified and demonstrated,
  repaired with minimal scope, and supported by relevant negative tests.
  Sanitizer coverage limits are disclosed.
- [ ] `FEAT-001`–`FEAT-005`: The selected feature exists in the actual
  language/STL/Qt toolchain, and container lifetime/invalidation,
  performance claims, portability and removed API usage are reviewed.
- [ ] `FEAT-007`: Applicable modern alternatives were evaluated using
  `MODERN_LANGUAGE.md`; no feature is forced without a semantic benefit.
- [ ] `FEAT-008`: Constraints, constant evaluation, ranges, comparison and
  decomposition preserve actual semantics and have relevant negative tests.
- [ ] `FEAT-009`: No TU-local exposures, unsafe using declarations, dishonest
  exception specifications or unnecessary preprocessor logic.
- [ ] `FEAT-010`: Reflection, expansion, splicing and pack indexing have
  actual toolchain probes and required fallback; Contracts obey FEAT-006.
- [ ] `FEAT-011`: Migration status and replacements are checked against
  `COMPATIBILITY_AND_MIGRATION.md`, Annex C/D and target evidence.
- [ ] `MOD-013` / `MOD-014`: Canonical declaration ownership, module
  attachment, reachability, consistent redeclarations and ODR are reviewed.
- [ ] `ATTR-005`: Deprecation has an actionable replacement and migration
  criteria; redeclaration does not silently reverse deprecation.
- [ ] `FEAT-012`: Deleted operations express real prohibitions and have
  negative overload/construction tests; draft reason syntax is gated.
- [ ] `FEAT-013`: I/O uses appropriate ownership, state/error checks,
  size limits, encoding and concurrency semantics.
- [ ] `FEAT-014`: Time uses typed clocks/units; calendar, DST and conversion
  ranges are handled at the correct boundary.
- [ ] `FEAT-015`: Literal encoding, lifetime, embedded NULs and ownership
  are explicit; no pointer-identity or sanitization assumptions.
- [ ] `FEAT-016`: Diagnostic capture is bounded and feature/link verified;
  symbolization failures, privacy and execution context are considered.
- [ ] `FEAT-017`: ISA/assembly boundary, fallback, ABI, dispatch and evidence
  are justified; no substitution for C++ memory synchronization.
- [ ] `FEAT-006`: C++26 is not described as ISO-final or downgraded
  solely because the DIS ballot failed. Draft Contracts are not added
  to production/public APIs by default. Approved experiments have
  isolated opt-in use, verified toolchain/flags, recorded evaluation
  semantics, a fallback and checked/ignored-mode tests; SAFE-010
  validation remains always-on.
- [ ] `SAFETY_AND_LIFETIME.md` and `CPP20_26_FEATURES.md` were consulted
  for changes involving the relevant risks.

- [ ] `SAFE-021`–`SAFE-028`, `BLD-018`–`BLD-019`: Pre-Safety is explicit,
  target-local, capability-probed and consistent across participating units;
  diagnostic-specific negative tests distinguish configured checks from
  verified coverage. No unsupported or experimental check is silently enabled
  or disabled. No UB-free claim follows from a clean build.

## Core Guidelines And Performance

- [ ] `CORE-001`: Applicable upstream rule families and specific rules were
  considered; the review is not a blanket claim of conformance.
- [ ] `CORE-002`: Material exceptions, version differences and ABI boundaries
  have a reason, risk assessment and verification.
- [ ] `CORE-003`: Relevant diagnostics, analysis, tests and sanitizer evidence
  are reported accurately; suppressions are scoped and justified.
- [ ] `PERF-001` / `PERF-002`: Complexity, workload and relevant resource costs
  were considered; intrusive optimization has a concrete need and baseline.
- [ ] `PERF-003`: Speed/space claims use comparable optimized builds and
  repeatable measurements, or are explicitly NOT VERIFIED.
- [ ] `PERF-004` / `PERF-005`: Algorithms, containers, copying, allocation,
  locality and compile-time choices preserve semantics, lifetime and ABI.
- [ ] `CST-001`–`CST-014`: Material limits have a real purpose, provenance, scope and owner; distinguish intrinsic constraints, admission, batch sizes, quotas and resource budgets from lifetime product capacity. Preserve security, complete results, typed failure and transaction semantics. No arbitrary increases, global limits module, speculative policies or platform presets; applicable boundary, scale and recovery evidence is recorded.
- [ ] `PERF-006`: Critical path budgets, contention, blocking, cancellation
  and resource bounds are respected where applicable.
- [ ] `PERF-007`: Intrusive techniques have evidence, support checks and
  a valid fallback or target restriction; safety and semantics remain intact.
- [ ] `PERF-008`: Behavior tests and comparable measurements cover the
  optimization; regression workloads are reproducible when practical.

- [ ] `PERF-009`: Data-oriented architecture was assessed where relevant; Measure working-set size, useful bytes per cache line and end-to-end traversal; AoS can win when complete entities are consumed. Do not assume ECS or packed layouts are inherently faster.
- [ ] `PERF-010`: Minimum work was assessed where relevant; Prove invalidation, concurrency, exception and observable ordering semantics; account for cache footprint, hit rate and worst-case work. Fuse loops only when locality or traffic actually improves.
- [ ] `PERF-011`: Algorithm and representation was assessed where relevant; Compare linear scans, flat hashing, trees and indexed storage at realistic sizes; include adversarial inputs, memory footprint and invalidation. Big-O alone is not a latency estimate.
- [ ] `PERF-012`: Cache and data movement was assessed where relevant; Measure cache/TLB behavior and bytes transferred. Prefetching, compression and alignment may increase work, footprint or contention; verify bounds and valid object representation.
- [ ] `PERF-013`: Allocation architecture was assessed where relevant; Preserve alignment, overflow checks, live-object construction/destruction and resource lifetime. Bound memory and define exhaustion/upstream behavior; measure retention and fragmentation as well as throughput.
- [ ] `PERF-014`: Compile-time specialization was assessed where relevant; Check feature support and cost of constant evaluation, template instantiation, binary growth and instruction cache. Do not replace runtime input validation with compile-time constraints.
- [ ] `PERF-015`: Zero-overhead abstractions was assessed where relevant; Compare static dispatch, devirtualization, type erasure and virtual dispatch as appropriate. Keep dynamic dispatch where runtime extensibility or ABI requires it; inspect generated code and avoid indiscriminate inlining.
- [ ] `PERF-016`: Zero-copy pipelines was assessed where relevant; Prove extent, lifetime, aliasing, invalidation, synchronization and async completion. Copy deliberately when isolation, locality or lifetime requires it; measure actual bytes moved.
- [ ] `PERF-017`: Hot-path prioritization was assessed where relevant; Use Amdahl's law as a model, not a guarantee. Separate startup, steady-state, cold/warm and failure paths; consider total CPU time and latency distributions.
- [ ] `PERF-018`: Vectorization was assessed where relevant; Inspect optimization reports and assembly; verify aliasing, alignment, tails, feature detection, floating-point behavior and scalar equivalence. Check supported C++/STL versions and compare across target CPUs.
- [ ] `PERF-019`: Microarchitecture was assessed where relevant; Use counters and generated code; branchless execution can perform unnecessary work, unrolling can inflate code, and software prefetch can harm caches. Never invent compiler assumptions.
- [ ] `PERF-020`: Concurrency and coherence was assessed where relevant; Measure scaling, queue depth, wakeups and tail latency. Lock-free/wait-free claims require a progress proof, valid atomic memory orders and reclamation; compare against simple locks and account for backpressure.
- [ ] `PERF-021`: Hardware and topology was assessed where relevant; Isolate specialized backends; verify CPU and OS feature support, portable fallback or explicit restriction. Measure remote-memory traffic and scaling; do not hardcode cache line sizes or pin threads without evidence.
- [ ] `PERF-022`: Compiler and binary optimization was assessed where relevant; Keep target-local settings and reproducible profiles. Check code size, cold paths, build cost, deployment ISA and numerical semantics. Never enable fast-math or native-only ISA globally without a compatible contract.
- [ ] `PERF-023`: Performance counters was assessed where relevant; Record tool, event definitions, hardware, units and sampling/multiplexing limits. IPC alone is not a speed metric; unavailable counters must be reported, not invented.
- [ ] `PERF-024`: Regression budgets was assessed where relevant; Use stable dedicated runners, repeated samples, noise-aware tolerances and baseline revisions; do not hardcode universal percentages or fail ordinary unit tests on noisy timing.
- [ ] `PERF-025`: Safety and correctness was assessed where relevant; Use applicable negative tests, differential tests, sanitizers and static analysis; report coverage limits. No finding does not prove absence of UB; separate sanitized from optimized benchmark builds.
- [ ] `PERF-026`: Hardware ceilings was assessed where relevant; For arithmetic kernels use Roofline min(peak compute, bandwidth × arithmetic intensity) with consistent units and memory level; for dependent loads use latency/critical-path bounds, and for I/O use measured device/network limits. State assumptions and uncertainty.
- [ ] `PERF-027`: Scientific benchmarking was assessed where relevant; Record compiler/STL/flags, machine/OS, workload sizes/distributions, warmup, repetitions, dispersion, thermal/frequency conditions and output validation. Prevent dead-code elimination; distinguish micro, component, end-to-end and stress benchmarks.
- [ ] `PERF-028`: Kernel and asynchronous I/O was assessed where relevant; Preserve resource limits, cancellation, partial I/O, deadlines and error handling; compare under representative concurrency. Kernel bypass requires explicit deployment/security justification; keep platform adapters.
- [ ] `PERF-029`: GPU and heterogeneous compute was assessed where relevant; Compare full pipeline latency and throughput with optimized CPU baseline; validate precision, device availability, fallback and error handling. Do not assume GPU wins on small workloads.
- [ ] `PERF-030`: Energy efficiency was assessed where relevant; Record energy measurement source and workload; compare joules per operation alongside latency and throughput. Distinguish measured power from estimates and control thermal throttling.
- [ ] `PERF-031`: Startup and binary footprint was assessed where relevant; Measure cold/warm startup, binary sections, page faults and working set; defer initialization only if semantics and first-use latency remain acceptable. Avoid template/inlining bloat without benefit.
- [ ] `PERF-032`: Real-time and tail latency was assessed where relevant; Measure p50/p95/p99/p99.9 with adequate samples, overload and cancellation; avoid coordinated omission. Analyze worst-case blocking, allocation, scheduling and page faults; a benchmark alone cannot prove a hard deadline.
- [ ] `PERF-033`: Serialization and numerical contracts was assessed where relevant; Preserve format compatibility, endianness, alignment, hostile-input validation, overflow and error bounds. Compare meaningful accuracy and throughput; do not silently reduce precision or use unsafe bit reinterpretation.
- [ ] `PERF-034`: Dependency and build cost was assessed where relevant; Measure clean/incremental build time and memory separately from runtime; preserve module architecture, feature support and reproducibility. Do not trade correctness or maintainability for unsupported claims.
- [ ] `FEAT-018`: Hive selection, survivor/erased-handle lifetime, ordering, capacity and allocator contracts are verified.
- [ ] `FEAT-026`–`FEAT-033`: Container selection follows the family guides; proven bounds, full/empty behavior, ownership, invalidation, memory/occupancy, allocator and equivalent performance baselines are reviewed. New APIs have exact feature probes; no mechanical vector replacement or unverified native claim.
- [ ] `FEAT-034`–`FEAT-039`: Scalar type choices preserve domain, width, signedness, intermediate range, precision, conversion safety, layout and ABI. Optional aliases and exact API names are probed on supported toolchains; tests cover numeric boundaries and floating-point special values when applicable. Performance claims use equivalent accuracy and actual target measurements.
- [ ] `FEAT-019`: Embedded resources use verified standard parameters, explicit bytes/length and required-resource detection.
- [ ] `FEAT-020`: Resource provenance, size limits, deterministic fallback, dependency tracking and secret exclusion are verified.
- [ ] `PERF-036`: SIMD uses the current API, exact compile/link/runtime evidence and explicitly gated preview if applicable.
- [ ] `PERF-037`: CPU/OS feature and ABI boundaries, portable fallback and deployment tests are explicit.
- [ ] `PERF-038`: Extents, aliasing, alignment, tails and data layout/cache tradeoffs are proved.
- [ ] `PERF-039`: Numeric contracts, masked operations, reductions and gather/scatter safety are preserved.
- [ ] `PERF-040`: Equivalent scalar/auto/SIMD workloads, correctness oracles and reproducible samples support performance claims.
- [ ] `PERF-035`: Continuous optimization and portability was assessed where relevant; Revalidate affected target configurations, maintainability, API/ABI and trade-offs. Revert or reject changes without justified benefit; report remaining bottlenecks and NOT VERIFIED surfaces. No unbounded optimization loop.

- [ ] Performance teaching figures preserve correct geometry, continuous
  stacked-bar boundaries, readable labels and units; rendered evidence is
  inspected or reported NOT VERIFIED. Worked code examples distinguish
  assumptions, correctness and measurement claims. The main performance guide
  includes contextual examples rather than requiring readers to open a separate
  chapter for every rule.

## Errors, Ownership, And Platforms

- [ ] `PERF-041` — Check metric units, cost, concurrency, snapshot/reset behavior, overload handling and disabled-path tests.
- [ ] `ERR-005`, `RES-001` — Verify rollback on failure, exactly-once release, safe diagnostics and redaction without duplicate logging.
- [ ] `PLT-003` — Verify shared backend semantics, capability selection, forced fallback and unsupported paths.
- [ ] `ERR-001`: Recoverable failures use `std::expected` or an equivalent.
- [ ] `ERR-004`: No error is swallowed or converted into fake success.
- [ ] `RES-001`: Every acquired resource has deterministic RAII ownership.
- [ ] `RES-002`: No raw owning pointer or scattered cleanup was introduced.
- [ ] `PLT-001`: Platform macros remain at platform boundaries.
- [ ] `PLT-004`: Native resources are isolated behind safe adapters.

## Application Icons And Branding

- [ ] `APP-001`: Product identity and all source compositions are human-approved;
  no unauthorized redraw, recolor, crop, plate, shadow, or mask was introduced.
- [ ] `APP-002`: Canonical masters, Apple/non-Apple compositions, generated native
  artifacts, and in-application marks have distinct ownership.
- [ ] `APP-003`: Native resources are attached through target-local platform
  packaging boundaries and do not leak into domain/application modules.
- [ ] `APP-004`: Apple icon packaging uses the selected native workflow without
  double masking or hand-edited generated project state.
- [ ] `APP-005`: Android adaptive layers respect the 108 dp layer contract, the
  centered 66 dp safe zone, mask-free foreground artwork, and claimed themed
  icon support.
- [ ] `APP-006`: Windows multi-representation assets and Linux hicolor/desktop
  icon names match the actual packaging model.
- [ ] `APP-007`: In-application marks are crisp, full-opacity when active,
  high-DPI aware, contrast-safe, and not blindly reused launcher/store images.
- [ ] `APP-008`: Generation is deterministic and idempotent; approved masters are
  not overwritten and generated files are not stale hand edits.
- [ ] `APP-009`: Static checks validate dimensions, representations, metadata,
  references, alpha policy, and installed icon-name consistency.
- [ ] `APP-010`: Rendered evidence comes from the packaged product in every
  claimed launcher, shell, store, desktop, and in-application context.
- [ ] `APP-011`: Package bytes and caches were diagnosed before approved artwork
  was changed to chase stale system output.
- [ ] `APP-012`: Every requested platform icon surface is reported independently
  as `PASS`, `FAIL`, or `NOT VERIFIED`.
- [ ] `APP-003`: Current official SDK/OS/browser/store requirements, source URLs,
  review date, supported versions and packaging matrix were recorded.
- [ ] `APP-004`: Supported native Apple material and appearance variants are
  authored and compiled; older deployment behavior is verified separately.
- [ ] `APP-005`: Android API qualifiers, themed/legacy resources and distinct
  store/notification artwork are validated when applicable.
- [ ] `APP-006`: MSIX scale/target-size/theme variants, Linux package/window
  identity and Web/PWA icon purposes, masks and served resources are verified
  for the claimed packaging models.
- [ ] `APP-009`/`APP-012`: Static, native compile, package/deployment, installed
  appearance and store evidence are distinct; unavailable stages are marked
  NOT VERIFIED without inheriting success.

## Qt Quick UI

- [ ] `GUI-001`: New Qt UI uses Qt Quick, QML, and Qt Quick Controls.
- [ ] `GUI-002`: Qt Widgets appears only behind an explicit documented exception.
- [ ] `GUI-003`: Domain and application behavior remains in C++ modules.
- [ ] `GUI-004`: QML contains presentation behavior, not authoritative business logic.
- [ ] `GUI-005`: The QML/C++ presentation contract is small and typed.
- [ ] `GUI-007`: Flows, states, components, and design tokens were defined before implementation.
- [ ] `GUI-008`: Layout works beyond one hard-coded window size.
- [ ] `GUI-009`: Keyboard focus and accessibility were considered and verified.
- [ ] `GUI-011`: Work on the GUI thread cannot block interaction.
- [ ] `GUI-012`: QML is registered with `qt_add_qml_module` and target-local Qt dependencies.
- [ ] `GUI-013`: C++ presentation behavior and relevant QML interaction have coverage.
- [ ] `GUI-014`: QObject/QML/RAII ownership is explicit.
- [ ] `GUI-015`: An unspecified user-facing interactive application was not silently reduced to CLI-only.
- [ ] `GUI-016`: Any secondary CLI shares application/domain modules and does not replace or duplicate the primary UI.
- [ ] `GUI-017`: The UI has a product-specific hierarchy and interaction
  rationale rather than a generic repetitive recipe.
- [ ] `GUI-018`: New Qt Quick repositories keep QML and visual assets under an
  explicit top-level `ui/` boundary.
- [ ] `GUI-019`: QTP0004 is selected with a minimum-version-compatible guard
  before QML module registration, and missing generated `.qmltypes` diagnostics
  are not mistaken for an earlier Generate failure.
- [ ] `GUI-020`: Nested `QML_ELEMENT` adapter headers are reachable through the
  owning QML target's include directories; generated registration files are not
  edited.
- [ ] `GUI-021`: A QML-creatable QObject is not `final`; any final presentation
  type has an explicit non-creatable registration and ownership strategy.
- [ ] `GUI-022`: At least one clean Qt-enabled full build compiled generated Qt
  sources and linked the requested graphical executable.
- [ ] `GUI-023`: The screen has a documented layout contract covering bounds,
  columns, gutters, shared alignment lines, spacing, repeated metrics, safe
  insets, and region sizing behavior.
- [ ] `GUI-024`: Repeated controls and parallel regions preserve intentional
  edge, center, baseline, size, and gap relationships.
- [ ] `GUI-025`: Compact, standard, and wide compositions avoid accidental dead
  space, edge-pinned task content, clipping, and unbounded stretching.
- [ ] `GUI-026`: Rendered screenshots passed a detail review across required
  sizes, appearance modes, and representative content states.
- [ ] `GUI-027`: Every QML API is valid on the exact instantiated type and
  declared minimum Qt version; strict lint and runtime creation both pass.
- [ ] `GUI-028`: The Controls style strategy is explicit; custom delegates use
  a supported customizable style selected before QML loads, or native controls
  stay within their documented customization surface.
- [ ] `GUI-029`: Geometry dependencies are acyclic, especially across
  ScrollView/editor content and implicit-size boundaries; no binding loop is
  accepted.
- [ ] `GUI-030`: Primary labels, translated text, popup/delegate rows, RTL or
  bilingual content, icons, indicators, focus rings, and hit targets remain
  readable, contained, and aligned.
- [ ] `GUI-031`: Fonts are system-resolved or bundled/licensed with verified
  fallbacks; no missing-font substitution warning remains.
- [ ] `GUI-032`: Strict lint and warning-fatal runtime interaction cover lazy
  controls and the primary flow; a timer-only launch is not the smoke gate.
- [ ] `GUI-033`: QML sources are project-relative and receive deterministic
  aliases before module registration; `ui/` is removed from resource identity,
  logical subdirectories remain, and module-root `Main` still loads.

## Build And Tests

- [ ] `BLD-002`: Module interfaces are registered in `CXX_MODULES` file sets.
- [ ] `BLD-003`: CMake changes are target-local.
- [ ] `BLD-004`: Project module targets enable `CXX_SCAN_FOR_MODULES` without
  enabling standard-library modules.
- [ ] `BLD-005`: No experimental standard-library module gate, capability probe,
  or metadata path remains.
- [ ] `BLD-008`: Neither language level nor project module architecture was
  silently downgraded.
- [ ] `BLD-010`: Toolchain guidance verifies project modules and does not
  require newer CMake solely for standard-library modules.
- [ ] `BLD-011`: No libc++ or libstdc++ module metadata is located or rewritten.
- [ ] `BLD-012`: Compiler-major support is backed by a full CI build, not version assumptions.
- [ ] `BLD-013`: Standard-library integration has one deterministic header path
  and no delivery-mode option.
- [ ] `BLD-014`: Generated Qt Quick/C++ projects preserve the combined baseline:
  module file sets, scanning, standard headers, Qt policy, and nested adapter
  include paths.
- [ ] `BLD-015`: Generated Qt projects run the baseline presentation preflight
  for every QML registration header without treating it as a substitute for a
  full Qt build.
- [ ] `BLD-016`: The minimum Qt version and selected customizable Controls style
  are explicit and identical across application, lint, tests, screenshots, and
  packaging.
- [ ] `BLD-017`: QML module artifacts and runtime targets use separate output
  roots; identical executable and URI names are supported, and strict lint uses
  the configured QML root with minimum-version-compatible options.
- [ ] `TST-001`: Behavior changes have relevant tests.
- [ ] `TST-003`: Invalid, boundary, and failure paths are covered where relevant.
- [ ] `TST-006`: Zero discovered tests are not reported as success.
- [ ] `TST-007`: Tests cover every claimed surface, including presentation and
  QML/GUI smoke coverage for a Qt product.
- [ ] `TST-008`: Critical containment, non-overlap, breakpoint, repeated-size,
  and alignment invariants have deterministic QML checks where practical.
- [ ] `TST-009`: Strict `qmllint` allows zero project warnings and warning-fatal
  runtime tests instantiate popups, dialogs, delegates, editors, and responsive
  branches used by the primary flow.
- [ ] `TST-010`: The same-name target/URI fixture clean-configures, fully links,
  lints the generated module, loads `Main`, passes warning-fatal readiness
  smoke, and verifies `bin/` plus `qml/<URI>/` outputs when Qt is available.
- [ ] `VER-001`: Configure, build, and tests have separate results.
- [ ] `VER-003`: Exact commands and pass/fail counts are present.
- [ ] `VER-006`: Final diff and `git diff --check` were inspected.
- [ ] `VER-008`: Evidence names the exact enabled features and targets; no
  disabled or unbuilt surface inherits another target's `PASS`.
- [ ] `VER-009`: A clean full build, all tests, and product smoke checks passed
  before a generated archive was labeled final.
- [ ] `VER-010`: Exact visual-review viewport sizes, appearance modes, content
  states, screenshots, and interaction paths are recorded.
- [ ] `VER-011`: Qt version, effective Controls style, strict lint command and
  warning count, runtime command, and project-owned warning count are recorded.
- [ ] `VER-012`: The actual runtime target, `qmldir`, and `.qmltypes` paths are
  recorded after final linking; earlier generated-source success is not treated
  as a successful GUI build.
- [ ] `VER-013`: The change has an explicit `V0`–`V4` verification level that
  matches its actual change surface and claim scope.
- [ ] `VER-014`: Production code compiled the affected production surface, or
  the skipped/unavailable compile layer is `NOT VERIFIED`.
- [ ] `VER-015`: Failure recovery resumed from the earliest invalidated stage
  instead of blindly restarting the complete pipeline.
- [ ] `VER-016`: Clean full verification was reserved for `V4` or structural
  state that actually required it.
- [ ] `VER-017`: Compatible build state was reused for routine `V1`/`V2` work.
- [ ] `VER-018`: Any prohibited or unavailable verification stage is reported as
  `NOT VERIFIED` and does not inherit success from another layer.

## Knowledge Consistency

- [ ] `KNO-001`: The change teaches agent behavior rather than adding unrelated product features.
- [ ] `KNO-002`: Executable examples still prove the documented rules.
- [ ] `KNO-003`: Incorrect examples are documentation-only and clearly labeled.
- [ ] `KNO-005`: Rules, task guides, review checks, patterns, and evals agree.
- [ ] `DOC-005`: Architecture diagrams match current dependencies.
- [ ] `DOC-008`: Canonical guides use domain-neutral examples unless the domain
  itself is the subject being taught.
- [ ] `VER-007`: The knowledge contract test passed.

## Final Report

- [ ] `REP-001`: Files changed are listed.
- [ ] `REP-002`: What and why are explained.
- [ ] `REP-010`: Qt reports name the style/version, lint result, runtime warning
  result, and interactions that instantiated lazy UI components.
- [ ] `REP-011`: The report names the selected verification level and rationale.
- [ ] `REP-012`: Skipped/unavailable stages and resulting `NOT VERIFIED` scope are explicit.
- [ ] `REP-003`: Configure/build evidence is exact for stages that were required and run.
- [ ] `REP-004`: Test count and result are exact.
- [ ] `REP-005`: Known limitations are explicit.
- [ ] `REP-006`: Any exception is justified.
- [ ] `REP-007`: Reflected corrections explain the durable lesson.
- [ ] `REP-008`: Multi-surface products report an enabled/evidence/result matrix
  with `PASS`, `FAIL`, or `NOT VERIFIED` for every requested surface.
- [ ] `REP-009`: UI reports include the visual acceptance matrix and disclose
  any alignment, overflow, density, typography, contrast, or responsive limit.

## Inline Finding Shape

```text
[Priority] RULE-ID — Short title

Explain the concrete defect, the input or environment that triggers it, and the
smallest useful remediation. Keep the line range tight.
```

Do not manufacture findings to fill categories. A clean review may have no
actionable comments.

## System architecture and production readiness
- [ ] ARC-009: Approved requirements, quality scenarios, constraints and style tradeoffs are recorded.
- [ ] ARC-010: Significant decisions have ADRs, consequences and evidence; diagrams match implementation.
- [ ] ARC-011: Module/target dependency fitness includes negative checks and actual build evidence.
- [ ] ARC-012 / ARC-013 / ARC-014: SOLID, domain ownership, patterns and invariants solve actual design pressures.
- [ ] ARC-015 / ARC-016: Distributed/offline behavior handles failures, retries, duplicate delivery, conflict and recovery.
- [ ] ARC-017 / ARC-018: Plugin ABI/lifecycle and data-oriented choices have appropriate safety and evidence.
- [ ] PRD-001 / PRD-002 / PRD-003: Observability, API contracts and security boundaries are explicit.
- [ ] PRD-004 / PRD-005 / PRD-006: Dependency provenance, deployment, migration, rollback and recovery are verified as applicable.
- [ ] PRD-007: Agent evaluation claims cite actual controlled runs, not scenario counts.
