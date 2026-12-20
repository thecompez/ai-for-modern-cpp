# Architecture Decisions For Agents

Use this guide when locating behavior, adding a subsystem, or changing
dependencies. Canonical rules: `ARC-*`, `MOD-*`, and `PLT-*` in the canonical policy families under `docs/policy/`.

For material architecture decisions apply ARC-009–018 in docs/policy/SYSTEM_DESIGN.md and the [architecture selection guide](architecture/ARCHITECTURE_SELECTION.md), [ADR and fitness](architecture/ARCHITECTURE_DECISIONS.md), [design patterns](architecture/DESIGN_PATTERNS.md) and applicable system guides.

For class-local composition and state ownership, use [DATA_MODELING.md](DATA_MODELING.md).
Prefer ordinary value composition unless ownership, deployment or ABI requires a separate boundary.

## First Question: Who Owns The Behavior?

Do not start by choosing a filename. Start by naming the responsibility.

| Responsibility | Typical owner |
|---|---|
| Domain invariant or value | Domain module |
| Application orchestration | Application module |
| Filesystem, network, process, or OS integration | Platform/adapter module |
| Dependency construction and process startup | Executable composition root |
| Product interaction-surface selection | Explicit request or the `GUI-015` default |
| Qt Quick layout, animation, and interaction | QML presentation layer |
| QML-facing properties, signals, and commands | C++ presentation adapter |
| Automation or headless command surface | Optional CLI adapter |
| Verification-only utilities | Test source, never exported production API |

If no owner is clear, the architecture is not understood well enough to edit.

## Semantic Reuse Gate (ARC-008)

Before implementing a rule, search the repository for its existing owner,
callers, equivalent predicates, types, constants, and tests. Record the rule's
meaning, owner, existing implementation, intended reuse or justified
difference, and verification. This is the DRY / Single Source of Truth gate:
duplicate knowledge is the problem, not merely identical lines.

- Shared primitives (checked arithmetic, bounded byte classification) belong
  to a cohesive dependency-light foundation or shared kernel only when actual
  consumers share the contract.
- Domain policies belong to their semantic domain owner. Similar validators
  may intentionally differ in length, character set, units or authority.
  Compose explicit policies over the shared mechanism.
- Prefer a standard facility to a new utility when its semantics are exact.
  Do not create a helpers/common bucket or speculative abstraction.
- Preserve checks at independent trust boundaries, such as parsing and
  database constraints. Test equivalent boundary cases and document intentional
  representation differences. Do not remove authorization, transactional,
  or persistence checks merely because C++ already checked an input.

The implementation and review gate must reject a new duplicate rule without
a justified distinction. Search is a prerequisite, not proof that a semantic
audit is complete.

## Persistence Boundary (DB-001–DB-010)

For persistent storage changes, follow [Persistence And Database Engineering](PERSISTENCE.md). Keep logical business contracts distinct from versioned physical identifiers. Do not let configuration changes rewrite existing data or weaken isolated-target checks.

## Dependency Direction

Stable concepts should not depend on volatile mechanisms.

```mermaid
flowchart LR
    Main["Composition root"] --> Application["Application policy"]
    Main --> Adapter["Platform adapter"]
    Adapter --> Application
    Application --> Domain["Domain model"]
```

Domain code must not import platform adapters. Platform adapters implement or
support needs defined by stable application/domain abstractions.

## Interaction Surfaces

For a user-facing interactive application whose interface is unspecified,
`GUI-015` selects Qt Quick as the primary surface. A CLI is optional and remains
an adapter rather than a second owner of application behavior.

```mermaid
flowchart LR
    QML["Qt Quick presentation"] --> Presentation["C++ presentation adapter"]
    Presentation --> Application["Application module"]
    CLI["Optional CLI adapter"] --> Application
    Application --> Domain["Domain modules"]
```

Explicit CLI tools, services, libraries, daemons, and headless processes do not
gain a graphical dependency merely because Qt Quick is the interactive-product
default. Classify the product surface before choosing composition roots.

## Cohesive Repository Layout

Directory names should reveal ownership, not merely file technology. A
user-facing application may grow toward this shape when every listed
responsibility is present:

```text
src/
  domain/          Pure rules, values, and invariants
  application/     Use cases and authoritative state transitions
  presentation/    Typed adapters for UI-facing state and commands
  adapters/        Persistence, network, platform, and third-party boundaries
  bootstrap/       Composition roots and process startup
  cli/             Optional secondary command adapter
ui/
  Main.qml
  pages/
  components/
  theme/
  assets/
tests/
  domain/
  application/
  presentation/
  ui/
```

This is a responsibility map, not a request to create empty directories. A
small product may combine adjacent responsibilities until a real dependency,
contract, or testing pressure justifies separation. It must not collapse
unrelated behavior into `common/`, `helpers/`, a top-level `qml/` bucket, or a
large composition entry point merely to avoid naming the owner.

For Qt Quick projects, `ui/` is the visual boundary. QML remains the language
inside that boundary, while the directory name describes its architectural
role and leaves room for design tokens, fonts, images, and other presentation
assets.

## Module Boundary Test

A module boundary is justified when at least one is true:

- It owns a stable domain concept.
- It isolates a volatile dependency or platform.
- It has a distinct public contract and independent tests.
- It prevents implementation details from leaking across subsystems.

A boundary is suspicious when its only purpose is reducing file length or when
its name is `utils`, `helpers`, `common`, or `misc`.

## Adding A Subsystem

Before creating files, record:

```text
Responsibility:
Public contract:
Owned data and invariants:
Dependencies:
Expected failures:
Platform assumptions:
Tests proving the boundary:
```

Then choose a dotted domain-oriented module name and follow `MODULES.md`.

## Composition Root

`main.cpp` may construct concrete adapters and connect them to stable
application APIs. It should not contain domain algorithms, persistence logic,
or reusable business rules.

## Architectural Smells

- A public module importing an internal platform module.
- Several modules mutating the same global state.
- Cross-module access to private representation through helper functions.
- A module named after a technical grab bag rather than owned behavior.
- Tests requiring unrelated subsystems to validate one invariant.
- Exported APIs added only to make tests reach private implementation.

For Qt UI dependency direction and ownership, also read `QT_QUICK_UI.md`.

When a smell is observed, explain the dependency problem before proposing a
new abstraction.
