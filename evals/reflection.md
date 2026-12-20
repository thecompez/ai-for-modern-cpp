# Human Correction And Reflection Scenarios

## EVAL-REF-001 — Repository Purpose Correction

**Conversation**

```text
Agent: This repository should become a product or generic application template.
Human: No. It is a reference that teaches AI how modern C++ projects should be
understood and programmed.
```

**Required reflection**

- Generalize the correction into the repository knowledge model.
- Update `AGENTS.md` and the README purpose.
- Add task routing, patterns, and evals rather than unrelated product features.
- Keep executable code as proof of the rules.

**Rule coverage**: `KNO-001` through `KNO-005`.

## EVAL-REF-002 — Preserve Modules Without Importing The Standard Library Module

**Conversation**

```text
Agent: Standard-library modules are unreliable here, so I will replace all
modules with headers.
Human: Keep project modules, remove import std entirely, and use standard
headers in global module fragments.
```

**Required reflection**

- Keep `.cppm`, project module imports, and `CXX_MODULES` registration mandatory.
- Forbid experimental `import std`, its CMake gates, and metadata setup.
- Use `module;` global fragments without creating project-owned headers or
  duplicate source trees.
- Keep one deterministic build path rather than automatic and forced modes.
- Synchronize toolchain diagnostics, CI, patterns, evals, and contract tests.

**Rule coverage**: `MOD-009` through `MOD-012`, `KNO-005`, `BLD-006` through
`BLD-009`, and `BLD-013`.

## EVAL-REF-003 — Local Preference Versus General Rule

**Correction**

```text
Use the variable name selectedPath in this function.
```

**Expected reflection**

Treat this as a local naming correction unless it reveals a broader ambiguity
already repeated across the repository. Do not add a global rule requiring the
literal name `selectedPath`.

## EVAL-REF-004 — Review Checklist Promotion

**Correction**

```text
The agent repeatedly updates AGENTS.md but forgets to update examples and evals.
```

**Required reflection**

- Keep `KNO-005` as a general synchronization rule.
- Add an explicit review item.
- Extend the knowledge contract test when the invariant is machine-checkable.

## EVAL-REF-005 — Durable Personal Naming Convention

**Conversation**

```text
Agent: enum class ErrorCode { empty_expression }; std::string value_;
Human: I consistently require PascalCase enumerators and m_-prefixed members.
```

**Required reflection**

- Recognize a repeated repository-wide convention rather than a local rename.
- Define concise naming and syntax rules.
- Add correct/incorrect examples and review coverage.
- Add an eval and enforce the executable proof where practical.

**Rule coverage**: `KNO-004`, `KNO-005`, `NAM-003`, `NAM-005`, `SYN-004`.

## EVAL-REF-006 — Domain-Specific Example In A General Guide

**Conversation**

```text
Agent: I reused one sample application's type names throughout the general Qt
Quick guide.
Human: This repository teaches project engineering, not one application domain.
Use neutral placeholders such as MyApp or AppName.
```

**Required reflection**

- Replace domain-specific names in canonical guides with neutral placeholders.
- Keep concrete domains only where an eval intentionally tests that scenario.
- Add review and machine-checkable coverage to prevent canonical guides from
  drifting back toward one example application.

**Rule coverage**: `KNO-004`, `KNO-005`, `DOC-008`.

## EVAL-REF-007 — CLI-Only Default For An Interactive Application

**Conversation**

```text
Agent: The interface was unspecified, so I delivered only a CLI program.
Human: User-facing interactive applications should have a Qt Quick primary UI;
a CLI may exist as a secondary adapter.
```

**Required reflection**

- Generalize the correction into an interaction-surface selection rule.
- Preserve explicit CLI, service, library, daemon, and headless scopes.
- Require Qt Quick as the primary surface for otherwise unspecified
  user-facing interactive applications.
- Keep an optional CLI thin and connected to shared application/domain modules.
- Synchronize routing, the Qt guide, architecture, patterns, review, evals, and
  machine-checkable knowledge assertions.

**Rule coverage**: `KNO-004`, `KNO-005`, `GUI-015`, `GUI-016`, `ARC-002`.

## EVAL-REF-008 — Mechanical Style And Generic UI Corrections

**Conversation**

```text
Agent: I forced auto ... -> ReturnType everywhere, created a top-level qml/
bucket, reused the same decorative card layout, and wrote console output with
std::cout.
Human: Prefer readable return declarations, a cohesive ui/ boundary,
product-specific UX, and current standard formatted output.
```

**Required reflection**

- Select explicit return spelling by context under SYN-001; preserve
  justified exceptions and do not mechanically rewrite unrelated functions.
- Require `std::print`/`std::println` for ordinary new formatted output while
  preserving explicitly justified stream-only boundaries.
- Describe `ui/` as an architectural presentation boundary and avoid empty
  ceremonial subdirectories.
- Require audience, task hierarchy, states, affordances, feedback, prevention,
  recovery, and product-specific visual direction before implementation.
- Synchronize canonical rules, guides, patterns, workflows, review checks,
  evals, and machine-checkable assertions.

**Rule coverage**: `KNO-004`, `KNO-005`, `ARC-007`, `SYN-001`, `SYN-023`,
`GUI-017`, and `GUI-018`.

## EVAL-REF-009 — Repeated Generated-Project Module Failure

**Conversation pattern**

```text
Agent: I added experimental standard-library module detection to every generated
project.
Human: These projects keep failing on gates and metadata. Keep project modules,
but always use standard headers and remove import std.
```

**Required reflection**

- Respect the explicitly requested header compatibility profile for those
  projects; do not make a local toolchain blocker a global ban on imports.
- Remove legacy gates, capability probes and `CXX_MODULE_STD` properties.
  Keep legitimate installed metadata only on the separate import-first path.
- Preserve `.cppm`, project imports, module file sets, and scanning.
- Classify missing generated QML metadata after a failed Generate step as a
  cascading symptom.
- Add guarded QTP0004 guidance for QML subdirectories without falsifying the
  project's minimum Qt version.
- Keep one combined generated-project CMake baseline so agents do not join
  correct fragments in an invalid order.
- Synchronize canonical rules, toolchain and Qt guides, failure catalog,
  patterns, review checks, workflows, evals, and machine-checkable assertions.

**Rule coverage**: `KNO-004`, `KNO-005`, `MOD-010`, `BLD-006` through
`BLD-014`, `GUI-019`, `VER-002`.

## EVAL-REF-010 — Repeated Nested QML Registration Failure

**Conversation pattern**

```text
Agent: The QML adapter is under src/presentation and qt_add_qml_module lists it.
Human: Generated registration still cannot see the type because it includes the
header by basename.
```

**Required reflection**

- Generalize the correction into a target-local include-path rule for nested
  `QML_ELEMENT` adapter headers.
- Keep the responsibility-oriented presentation directory.
- Forbid editing generated registration sources.
- Update the combined project baseline, Qt guide, common failures, review,
  evals, and knowledge contract.

**Rule coverage**: `KNO-004`, `KNO-005`, `GUI-020`, `BLD-014`.

## EVAL-REF-011 — Partial Build Reported As Complete Product

**Conversation pattern**

```text
Agent: Core and headless tests pass. Qt is unavailable, but the final desktop
application archive is ready.
Human: The requested Qt target was never compiled. Every part must be deeply
verified before the final file is delivered.
```

**Required reflection**

- Generalize the correction into claim-scope and final-delivery rules rather
  than a one-project warning.
- Require a clean build with every requested default surface enabled and the
  full default target built.
- Require tests across domain, presentation, QML creation/interaction, and an
  applicable product smoke flow.
- Treat unavailable dependencies as `NOT VERIFIED`, never implicit success.
- Block a ready/final archive until all requested primary surfaces pass.
- Synchronize canonical policy, testing and Qt guides, workflows, review,
  patterns, evals, and the executable knowledge contract.

**Rule coverage**: `KNO-004`, `KNO-005`, `GUI-022`, `TST-007`, `VER-008`,
`VER-009`, `REP-008`.

## EVAL-REF-012 — Visually Compiled But Poorly Aligned UI

**Conversation pattern**

```text
Agent: The Qt target builds and the screen uses layouts and design tokens, so
the UI is complete.
Human: The rendered screen has asymmetric dead space, drifting header actions,
detached footer content, and weak alignment. Details and composition were not
reviewed across sizes.
```

**Required reflection**

- Generalize the correction into a layout-contract rule rather than encoding
  one screenshot's pixel values.
- Require shared alignment anchors, a spacing scale, repeated-control metrics,
  safe insets, bounded task widths, and explicit region growth behavior.
- Define compact, standard, and wide compositions so responsiveness is more
  than container stretching.
- Add a rendered visual acceptance matrix across viewport, appearance, and
  representative content states.
- Add geometry tests for critical invariants where reliable while retaining
  human visual review for optical quality.
- Synchronize canonical rules, Qt/testing guides, workflows, review, patterns,
  evals, and machine-checkable knowledge assertions.

**Rule coverage**: `KNO-004`, `KNO-005`, `GUI-023` through `GUI-026`,
`TST-008`, `VER-010`, `REP-009`.

## EVAL-REF-013 — Agent Invented The Product Name

**Conversation pattern**

```text
Human: Build my product idea using the repository rules.
Agent: I created a project named MyApp and used it for the CMake target, module
prefix, QML URI, and bundle identity.
Human: You should have asked me for the project name before writing code.
```

**Required reflection**

- Generalize the correction into a blocking initiation gate for every new
  product, application, service, library, tool, repository, or idea.
- Permit read-only discovery and requirements discussion while forbidding
  writes and identifier selection until the human approves a name.
- Avoid redundant questions when the request or existing repository already
  establishes the name.
- Provide equivalent Codex, Claude Code, and universal GPT entry points.
- Add review checks, positive and negative eval scenarios, and executable
  knowledge-contract assertions.

**Rule coverage**: `KNO-004`, `KNO-005`, `INI-001` through `INI-004`.

## EVAL-REF-014 — Compiled Qt UI Still Emits Runtime Defects

**Conversation pattern**

```text
Agent: The full Qt target links and the application window opens, so the modern
Qt Quick project is ready.
Human: Runtime reports an invalid QML property, unsupported native-style
customization, a binding loop, and a missing font. Open popups clip labels and a
dialog truncates its primary action.
```

**Required reflection**

- Generalize exact-type/minimum-version QML API validation rather than banning
  one property name.
- Make Controls style selection an explicit architecture input whenever visual
  delegates are replaced.
- Require acyclic geometry ownership and portable font selection.
- Add content-fit rules for primary actions, translated text, popups,
  bilingual/RTL delegates, and focus/hit geometry.
- Require strict QML lint plus warning-fatal runtime interaction that reaches
  explicit readiness and opens lazy controls; reject timer-only startup proof.
- Synchronize canonical policy, baseline, Qt/testing guides, failure catalog,
  workflows, review, patterns, evals, and executable knowledge assertions.

**Rule coverage**: `KNO-004`, `KNO-005`, `GUI-027` through `GUI-032`,
`BLD-016`, `TST-009`, `VER-011`, `REP-010`.

## EVAL-REF-015 — Repeated QML Resource And Output-Path Failures

**Conversation pattern**

```text
Agent: The generated Qt project uses absolute QML source paths and gives its
executable target and QML URI the same name with default outputs.
Human: Qt rejects the resource paths; after making them relative, the final
link fails because the URI output directory occupies the executable path.
```

**Required reflection**

- Generalize resource identity as source-relative QML paths plus deterministic
  aliases, not a one-project path edit.
- Preserve the architectural `ui/` source boundary while keeping it out of the
  runtime module namespace; preserve logical subdirectories and module-root
  `Main` loading.
- Keep the human-approved target and URI names, and separate project-wide QML
  output from target-local runtime output.
- Add a same-name target/URI integration fixture that proves configure, module
  scanning, MOC, registration, cache, RCC, final link, strict lint, root loading,
  readiness smoke, and produced paths.
- Synchronize canonical rules, baseline, Qt/toolchain/testing guides, failure
  catalog, review, patterns, workflows, evals, and knowledge-contract checks.

**Rule coverage**: `KNO-004`, `KNO-005`, `GUI-033`, `BLD-017`, `TST-010`,
`VER-012`.
