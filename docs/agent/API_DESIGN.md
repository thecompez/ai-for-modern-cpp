# Public API Design

Use this guide before exporting a symbol or changing a public contract.
Canonical rules: `API-*`, `ERR-*`, and `RES-*`.

## Contract Checklist

Every public operation should make these facts visible:

```text
Input ownership:
Input lifetime:
Output ownership:
Optionality:
Recoverable failures:
Exceptional failures:
Thread-safety assumptions:
Complexity or blocking behavior when important:
```

For aggregate design, semantic composition, optional revisions, and static
architectural enforcement, apply [DATA_MODELING.md](DATA_MODELING.md)
(MDL-001–MDL-008) alongside API-009. Choose the simplest explicit result
spelling for a stable contract (SYN-001); consult
[SYNTAX_AND_STYLE.md](SYNTAX_AND_STYLE.md#functions-and-results-syn-001)
for lookup-sensitive trailing returns and justified deduction.

## Type Selection

| Meaning | Preferred type |
|---|---|
| Owned text | `std::string` |
| Read-only non-owning text | `std::string_view` with clear lifetime |
| Non-owning contiguous sequence | `std::span` |
| Optional value | `std::optional<T>` |
| Recoverable result | `std::expected<T, E>` |
| Closed alternatives | `std::variant<...>` |
| Time and duration | `std::chrono` types |
| Filesystem path | `std::filesystem::path` |

Do not use a raw pointer or `bool` when the real contract is ownership,
optionality, or a structured failure.

For borrowed views, range-returning functions and deferred callbacks, read
[`SAFETY_AND_LIFETIME.md`](SAFETY_AND_LIFETIME.md): a `span`, `string_view`,
`function_ref` or range is not an owner. The API must document the owner,
view lifetime and invalidation/cancellation rules. Consult
[`CPP20_26_FEATURES.md`](CPP20_26_FEATURES.md) before choosing a newer
container, callable adapter or feature unavailable in the minimum toolchain.

## Strong Types

Use a dedicated value type when primitive values have invariants, units, or
distinct domain meaning. Validate during construction or through an explicit
factory returning `std::expected`.

## Concepts

Use a concept when a public template relies on a meaningful operation set or
type category.

```cpp
template <typename T>
concept TextRenderable =
    requires(const T& value) {
        { value.toText() } -> std::convertible_to<std::string>;
    };
```

Avoid unconstrained public templates whose errors appear deep inside an
implementation. Also avoid concepts that merely rename `typename` without
improving diagnostics or safety.

## Policy-Based Value Construction (API-009)

Separate a reusable validation mechanism from its rule owner. A meaningful
concept can constrain a static policy that accepts raw input and returns a
typed result; the policy's function must still validate each runtime value.
When the invariant is intrinsic, prefer an owning strong type whose factory
rejects invalid input and whose copy, move and assignment preserve validity.
Distinct semantic tags can prevent mixing identifiers or codes even when
their byte profile is identical. Document any moved-from state, exception
guarantee and borrowed-view lifetime; disallow unsafe rvalue views.

Do not make every predicate a concept. Runtime identity resolution,
authorization, currency compatibility, fiscal state and database existence
require runtime checks at their owner. Keep invalid raw DTOs at boundaries
and convert before entering invariant-bearing domain types. Use compile-time
negative tests for wrong types/policies and runtime boundary tests for values.
A shared kernel must remain cohesive, dependency-light and evidence-driven.

## Attribute Contracts

Choose API attributes for real contracts, not decoration. See
[`ATTRIBUTES.md`](ATTRIBUTES.md) and `SYN-008`: apply `[[nodiscard]]` when
ignoring the result conceals a failure, but not to optional side-effect
outputs; use `[[deprecated]]` only with a planned migration. Restrict
compiler-specific attributes and layout hints at public API/ABI boundaries.

## Documentation

Exported APIs require English Doxygen comments that explain behavior,
invariants, ownership, and errors. Do not document obvious syntax while hiding
the actual contract.

## Compatibility

For public libraries, SDKs and frameworks, select and document module-only
or native modules with a justified import-based or independently textual
compatibility interface (or a qualified existing global-module bridge). Follow
[`LIBRARY_AND_SDK_DESIGN.md`](LIBRARY_AND_SDK_DESIGN.md) for ownership,
versioning, ABI, interface parity and external consumer qualification.

Treat public API changes as repository-level decisions. Prefer additive or
migration-friendly changes when compatibility matters. Do not preserve a bad
API blindly when the repository is still explicitly experimental; document the
decision either way.
