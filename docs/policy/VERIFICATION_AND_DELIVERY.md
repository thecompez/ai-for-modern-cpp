# Canonical Policy — Verification And Delivery

## 15. Testing And Verification Rules

- **TST-001** — Every behavior change MUST have relevant automated coverage
  when practical.
- **TST-002** — Tests SHOULD exercise public behavior rather than private
  implementation details.
- **TST-003** — Recoverable failures, invalid input, boundary values, and
  ownership behavior MUST be tested when introduced.
- **TST-004** — Tests MUST be deterministic and independent of external network
  or mutable global state unless explicitly classified as integration tests.
- **TST-005** — Temporary resources MUST use RAII cleanup.
- **TST-006** — A test command that discovers zero tests MUST NOT be reported as
  a successful test run.
- **TST-007** — Verification depth MUST cover every claimed product surface.
  For a Qt application this includes domain/application behavior, presentation
  behavior, QML creation or interaction smoke coverage, and the complete Qt
  integration build; a headless unit-test target alone is insufficient.
- **TST-008** — Critical responsive and geometry invariants SHOULD have
  deterministic QML tests where practical, including parent containment,
  non-overlap, breakpoint selection, repeated-control sizing, and primary
  alignment anchors. Automated geometry checks supplement rather than replace
  rendered visual review.
- **TST-009** — Qt Quick projects MUST run strict QML lint with a zero
  project-warning budget and a warning-fatal runtime test under the selected
  Controls style. Tests MUST cover component creation plus enough interaction
  and representative content to instantiate lazy popups, dialogs, delegates,
  scrollable editors, and other primary-path components.
- **TST-010** — The generated Qt Quick baseline MUST have an integration
  fixture whose executable target and QML URI share the same name. When Qt is
  available it MUST clean-configure, fully build and link, run strict module
  lint, load `Main` through `loadFromModule`, run a warning-fatal readiness
  smoke, and verify distinct runtime and QML output paths. Without Qt the GUI
  fixture is `NOT VERIFIED`, not a core-test success.
- **TST-011** — For risk-relevant contracts, add deterministic property/differential
  tests and bounded fuzz or mutation checks where practical. Use an independent
  oracle, reproducible seeds and expected failure evidence; isolate unsafe
  negative fixtures. No finding is proof only of the exercised input space.
- **VER-001** — Configure, build, and test are separate results and MUST be
  reported separately.
- **VER-002** — Agents MUST stop a command chain after configure failure; later
  missing-build and zero-test messages are cascading symptoms.
- **VER-003** — Exact commands and exact pass/fail counts MUST be reported.
- **VER-004** — Warnings introduced by the change MUST be resolved.
- **VER-005** — Upstream experimental warnings MAY remain only when identified
  accurately and not caused by project code.
- **VER-006** — `git diff --check` and final-diff inspection are required before
  completion.
- **VER-007** — Documentation and agent-rule changes MUST run the applicable
  knowledge contract test. For V0-only changes, do not build or run unrelated
  suites; executable changes additionally require their actual affected gates
  under VER-013–018.
- **VER-008** — Verification claims MUST match the exact configured feature set
  and targets that ran. Disabled, dependency-skipped, unavailable, or unbuilt
  deliverables MUST be reported as `NOT VERIFIED`, never inferred from another
  target's success.
- **VER-009** — Before delivering a generated project archive or calling it
  ready, an agent MUST use a clean build tree to configure all requested default
  features, build the full default target, run all discovered tests with zero
  tests treated as an error, and run applicable product smoke checks. If the
  required SDK or runtime is unavailable, the artifact MAY be labeled a draft
  but MUST NOT be presented as a verified final deliverable.
- **VER-010** — Final Qt verification MUST record the exact viewport sizes,
  appearance modes, content states, screenshots, and interaction paths that
  were visually inspected. Any unreviewed required state is `NOT VERIFIED`.
- **VER-011** — Final Qt evidence MUST name the minimum Qt version, effective
  Controls style, strict `qmllint` command and warning count, runtime smoke or
  interaction command, and project-owned Qt/QML warning count. A clean compile
  with runtime warnings is not a clean Qt verification result.
- **VER-012** — Generated Qt project verification MUST record the actual runtime
  target path, QML output root, module `qmldir`, and `.qmltypes` path after the
  final link. Successful module scanning, MOC, RCC, registration, or QML cache
  generation before a failed final link is not a successful GUI build.
- **VER-013** — Every change MUST be classified as verification level `V0`
  through `V4` before final verification. The level is determined by the
  changed surface and claim scope, not by agent preference. PRF-007 limits
  execution ceiling, never reduces the required verification level.
- **VER-014** — Production C++ changes MUST compile the smallest affected
  production target. Qt/QML changes MUST build the affected Qt target when QML
  compilation/resource integration is part of that target, then run applicable
  lint and smoke checks. A user prohibition or unavailable toolchain changes the
  result to `NOT VERIFIED`; it does not create inferred success.
- **VER-015** — After a failure, rerun from the earliest verification stage
  invalidated by the fix. Source-only fixes do not require repeated configure;
  test-only fixes do not require a clean rebuild; CMake/toolchain fixes do.
- **VER-016** — Clean full verification is mandatory for `V4`, and for `V3`
  changes when build-system or toolchain state is invalidated. Routine `V1` and
  `V2` work MUST NOT clean-configure or rebuild unrelated targets by default.
- **VER-017** — A compatible configured build tree SHOULD be reused for `V1`
  and `V2`. If no compatible tree exists, configure once with the minimum
  feature set required to build the affected production surface.
- **VER-018** — Required verification skipped by explicit user instruction,
  missing SDK/runtime, unavailable platform, or environment restrictions MUST be
  reported as `NOT VERIFIED` at that layer and in every claim that depends on it.
- **VER-019** — A public library/SDK interface or distribution change MUST
  verify the applicable V3/V4 gate, including clean external consumer projects
  against an installed package, public header self-containment, module imports,
  representative behavior/error parity across promised interfaces, and
  supported mixing/linkage configurations. Review declaration attachment and
  ODR/ABI explicitly; a green link alone is insufficient. Unqualified compiler,
  package-manager or compatibility claims MUST remain `NOT VERIFIED`.
- **VER-020** — Before accepting new or changed C++ APIs or distributable
  packages, check SYN-028–032 and API-001–002 against the affected declarations
  and factual file metadata. Public libraries/SDKs MUST provide a reproducible
  Doxygen configuration or documentation target covering .cppm and public
  headers, with warnings for undocumented contracts and invalid documentation.
  Execute the applicable documentation, formatting and package checks; inspect
  actual warnings/output and record tool versions. Report unavailable tools,
  unqualified parser syntax and unresolved legal metadata separately; no
  documentation, IDE, package-manager or release readiness claim without
  corresponding evidence. Scope routine checks to affected surfaces.
- **VER-021** — Dependency strategy changes require the applicable V3/V4 gate:
  build and link actual consumers, test installed package closure, and check
  incompatible binary rejection where the binary mode is supported. For source
  integration, verify one compilation per compatible configuration and no
  unintended binary dependency or duplicate definitions. Record provider,
  versions, toolchain, runtime/ABI, configuration and limitations. A probe is
  representative evidence, not a universal compatibility guarantee.

Verification levels:

| Level | Typical change | Required final gate |
|---|---|---|
| `V0` | Documentation, comments, non-executable policy/metadata | Relevant contract checks + final diff; no build unless executable behavior changed |
| `V1` | Local QML/presentation/resource change without C++/CMake topology changes | Affected Qt target when applicable + relevant lint/smoke + visual evidence for visual claims |
| `V2` | Ordinary target-local C++ behavior or bug fix | Affected production target + directly relevant tests/smoke |
| `V3` | CMake, module graph, public API, dependency, Qt registration/resource topology, platform boundary | Configure as required + all affected production surfaces + relevant integration tests |
| `V4` | Release, final archive, major milestone, toolchain qualification, explicit full verification | Clean configure + full default build + all tests + applicable lint/smoke/visual gates |

The default implementation loop is incremental. The `V4` final gate retains the
strict full-build workflow:

```bash
cmake -S . -B build/verify -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/verify --parallel --target all
ctest --test-dir build/verify --output-on-failure --no-tests=error
```

See `docs/agent/TESTING_AND_VERIFICATION.md`.

---

## 16. Documentation And Knowledge Rules

- **DOC-001** — Source comments and repository technical documentation MUST be
  written in English.
- **DOC-002** — Documentation MUST explain decisions, boundaries, and failure
  modes rather than restating syntax.
- **DOC-003** — Good and bad examples MUST be labeled unambiguously.
- **DOC-004** — Bad examples MUST NOT be added as normal build inputs.
- **DOC-005** — Architecture diagrams MUST match the current dependency graph.
- **DOC-006** — A rule should be short, testable, general, and owned by one
  canonical location.
- **DOC-007** — Task guides MAY elaborate a rule but MUST NOT redefine it.
- **DOC-008** — Canonical guides and general-purpose examples MUST use
  domain-neutral placeholder names unless a concrete domain is the behavior
  being taught. Scenario-specific evals MAY use concrete domains.

---

## 17. Security And Tool Rules

- **SEC-001** — Secrets, tokens, private endpoints, and machine-specific paths
  MUST NOT be committed.
- **SEC-002** — Local active MCP configuration belongs in `.mcp.json` and MUST
  remain ignored.
- **SEC-003** — Prefer the smallest useful permission set: read-only context,
  local git, remote read access, build/test tools, then write capability only
  with explicit intent.
- **SEC-004** — Deployment, payment, production database, destructive, or broad
  write tools require explicit user authorization.
- **SEC-005** — Destructive operations require exact targets and prior
  read-only resolution.
- **SEC-006** — External dependencies require a strong reason and a documented
  ownership/update strategy.

See `docs/MCP.md` for the MCP safety model.

---

## 18. Change, Commit, And Release Rules

- **CHG-001** — Commits MUST be cohesive and use precise imperative titles.
- **CHG-002** — Pull request summaries MUST state what changed, why, how it was
  tested, known limitations, and intentional exceptions.
- **CHG-003** — Tags, releases, deployments, and publishing require explicit
  human approval.
- **CHG-004** — Agents MUST NOT stage, commit, push, or open a pull request
  unless the user requested that workflow. An explicitly authorized persistent
  project delivery policy may cover routine incremental delivery without
  repeated confirmation; `execute` and `resume` alone do not grant it.
- **CHG-005** — Before any authorized commit, inspect repository-local Git
  identity, effective author and committer (`git var GIT_AUTHOR_IDENT`,
  `git var GIT_COMMITTER_IDENT`) and trusted project identity/history. Do not
  silently use root, host-derived, placeholder, unrelated or unapproved
  identities. If identity is absent or ambiguous, resolve it from trusted
  project configuration or explicit owner approval before committing. Set
  identity repository-locally when authorized; do not change global/system
  Git config. Verify actual commit metadata before push. Repair published
  identity only with explicit rewrite authorization, a checked remote head,
  and an exact force-with-lease; never overwrite concurrent commits.

Good commit titles:

```text
Add module-based version parser
Fix platform app data directory resolution
Define agent eval scenarios for module changes
```

Bad commit titles:

```text
Update code
Fix stuff
AI changes
```

---

## 19. Final Report Contract

Every completed implementation report MUST include:

- **REP-001** — Files changed.
- **REP-002** — What changed and why.
- **REP-003** — Exact configure/build commands and results for every stage
  required by the selected verification level; stages not required or not run
  MUST be identified instead of fabricated.
- **REP-004** — Exact test/lint/smoke commands, discovered test count when
  applicable, and results for every stage that ran.
- **REP-005** — Known limitations or unverified environments.
- **REP-006** — Any rule exception and its justification.
- **REP-007** — For reflected corrections, what was learned and why the new
  rule is general enough to keep.
- **REP-008** — Reports for multi-surface products MUST include a verification
  matrix that names each requested surface or deliverable, whether it was
  enabled, the exact target or test that exercised it, and its `PASS`, `FAIL`,
  or `NOT VERIFIED` result.
- **REP-009** — UI reports MUST list the visual acceptance matrix and any known
  alignment, overflow, density, typography, contrast, or responsive limitation;
  a generic statement such as "responsive and polished" is not evidence.
- **REP-010** — Qt UI reports MUST record the effective Controls style, Qt
  version, QML lint result, runtime warning result, and the interactions that
  instantiated popups, dialogs, delegates, editors, and other lazy components.
- **REP-011** — Every implementation report MUST name the selected verification
  level (`V0`–`V4`) and the reason that level matches the changed surface.
- **REP-012** — Skipped, prohibited, unavailable, or deferred verification
  stages MUST be listed explicitly with the resulting `NOT VERIFIED` scope.
- For a continuous mission, apply `EXE-008`: intermediate evidence is recorded
  at increment boundaries; a consolidated handoff is reserved for an actual
  termination condition.

Never report:

```text
It should work.
Probably fixed.
Tests should pass.
```

Report only observed evidence.

---

## 20. Forbidden Agent Behavior

Agents MUST NOT:

- Launch routine parallel subagents or reviewers when one bounded agent can
  complete the task.
- Continue repository exploration after ownership, scope, and verification path
  are known.
- Use web search as a substitute for repository-local evidence when current
  external facts are not required.
- Clean-configure and rebuild the entire project after every small source or QML
  edit when an incremental affected-surface gate is valid.
- Invent build, test, review, or tool results.
- Claim a performance improvement without representative measurements or
  remove correctness, validation or safety checks for speculative speed.
- Hide failures or present cascading errors as independent root causes.
- Replace modules with classic include architecture.
- Treat standard-library headers as permission to replace `.cppm`
  modules or create project-owned headers.
- Use `import std;` without exact CMake 4.5+ toolchain qualification,
  claim support from a version number or compile-only cross result, reuse
  incompatible BMIs, reintroduce retired gates, or rewrite vendor metadata.
- Place standard-library headers inside a named module purview rather
  than its global module fragment.
- Add legacy project headers without a justified boundary.
- Add raw ownership, manual cleanup, or global mutable state casually.
- Scatter platform macros through domain logic.
- Reuse one precomposed application icon unchanged across Apple, Android,
  Windows, Linux, and in-application surfaces without a verified
  platform-composition contract.
- Put an Apple-style rounded composition or another pre-applied mask inside
  an Android adaptive foreground, or hide safe-zone defects with another
  circular or rounded plate.
- Call application icon work complete because source PNGs were generated
  while native targets, manifests, catalogs, installers, launchers, or
  packaged system contexts were not verified.
- Change public API names or unrelated subsystems without need.
- Perform broad formatting-only rewrites during functional work.
- Add non-English source comments.
- Introduce lowercase or snake_case enum-class enumerators.
- Introduce trailing-underscore or unprefixed private data members.
- Mechanically rewrite unrelated functions into trailing-return syntax, or
  replace an explicit result with deduced auto during a style migration.
- Use iostream insertion for ordinary formatted console output when
  `std::print` or `std::println` expresses the operation.
- Choose Qt Widgets for a new Qt UI without an explicit, documented exception.
- Silently reduce an unspecified user-facing interactive application to a
  CLI-only deliverable.
- Put authoritative domain or application behavior in QML JavaScript.
- Produce a generic repetitive UI without a product-specific hierarchy,
  interaction rationale, or verified UX states.
- Mark a QML-creatable QObject `final` while relying on Qt's generated type
  registration to construct it.
- Claim that a Qt application is complete because only its core library, CLI,
  or headless tests built while the graphical target was disabled or unbuilt.
- Deliver a generated project as final when any requested primary surface is
  `NOT VERIFIED` because its SDK, runtime, build target, or smoke test was not
  available.
- Claim a UI is polished or responsive without rendered inspection at minimum,
  standard, and wide sizes and representative content states.
- Accept accidental dead space, drifting alignment lines, clipped peripheral
  controls, inconsistent repeated metrics, or edge-pinned task content merely
  because the QML uses layout containers.
- Customize Qt Quick Controls while silently inheriting a native platform style
  that rejects custom `background`, `contentItem`, `indicator`, delegate, or
  popup implementations.
- Use a QML property because a similar visual type exposes it, without verifying
  the exact instantiated type and declared minimum Qt version.
- Accept QML binding loops, missing-font substitution, unsupported-style
  customization, component-load errors, clipped popup rows, or elided primary
  actions because the executable still opens.
- Treat a timer-only GUI launch as proof that lazy controls and the primary
  interaction path are warning-free.
- Create a top-level `qml/` dumping directory for a new Qt Quick repository
  instead of an explicit `ui/` boundary.
- Pass absolute project QML paths to `qt_add_qml_module` without an explicit,
  verified resource-alias contract, or leak the architectural `ui/` prefix
  into the runtime module namespace.
- Allow a URI-derived QML output directory and an executable output file to
  resolve to the same path; preserve approved target/URI names and separate
  their output roots instead of renaming the product as a workaround.
- Report QML scanning, MOC, RCC, type registration, or cache compilation as a
  successful Qt build when the final executable did not link.
- Edit generated QML type registration files or omit target-local include paths
  for nested `QML_ELEMENT` presentation adapters.
- Treat the executable example as permission to accumulate unrelated showcase
  features.
- Turn human corrections into noisy one-off rules; generalize only durable
  lessons.

---

## 21. Multi-Agent Compatibility

For Claude Code:

- `CLAUDE.md` MUST point to this file.
- `.claude/commands/` workflows MUST preserve verification requirements.

For Codex:

- Repository-local skills under `.agents/skills/` MUST route back to this file
  and the applicable task guides.
- Expected file layout and commands MUST be explicit.
- Routine tasks MUST preserve the single-agent default and adaptive verification
  contract instead of spawning parallel review/exploration workers.

For GitHub Copilot and other agents:

- Public APIs, rule identifiers, module names, and examples MUST remain
  unambiguous and searchable.

All agent-specific workflows are adapters. The canonical policy files remain the source of
truth.
