# Modern Data Modeling And Compile-Time Architectural Enforcement

Canonical rules: MDL-001 through MDL-008 in [CPP_ENGINEERING.md](../policy/CPP_ENGINEERING.md).
Apply API-009, SYN-002, SYN-016, SAFE-002 and the feature gates as well.

## MDL-001 / MDL-003 — Choose Representation By Responsibility

| Need | Prefer | Reassess when |
|---|---|---|
| A few independent fields, no coupled behavior | Direct members | A real invariant, lifecycle or access pattern emerges |
| Passive transferable record | Transparent aggregate or independent value type | Mutation must enforce an invariant or wire schema differs |
| Cohesive private configuration, state, resources or dependencies | Named nested struct for passive fields; nested class when the group enforces its own invariant | Another owner needs the same concept independently |
| Tiny member type used in only one place | Unnamed class type only when the representation does not need its own name, diagnostics, public interface or tests | It starts carrying an independent concept |
| Reusable domain behavior/invariant | Named independent type composed by value when practical | A real ownership or binary boundary requires indirection |
| External callers need a stable boundary | Deliberate PImpl or opaque handle | The extra allocation, indirection or lifecycle cost exceeds the actual need |

A `struct` defaults to public member and base access; a `class` defaults to
private. Use the spelling to communicate intent, not as evidence of shared
layout, ABI, aggregate status or serialization. Configuration, state,
dependencies, resources, metrics, identity, synchronization and hot/cold data
are examples of possible boundaries, not mandatory names or layers. Do not
create one-member wrappers solely for grouping; a strong value wrapper can
still be justified where it prevents substituting the wrong kind of value.

For example, keep immutable configuration separate from mutable worker
state. Protect the queue and its stop condition together. Snapshot task and
failure statistics under the same lock if readers need a consistent pair.
Independent diagnostics may use separate sampling (PERF-041). Declare the
worker after everything it borrows so shutdown precedes destruction.
A simple counter needs no nested State or Statistics type.

Present public aliases/constants, construction, operations and observers
before protected extension points and private types, helpers and storage.
Do not reorder members solely to satisfy this visual organization when the
change affects initialization, destruction, designated construction or ABI.
Keep nested implementation data private; naming a group does not encapsulate
it. Follow the [naming policy](NAMING.md) and [class layout rules](SOURCE_LAYOUT.md).
The [native fixture](../../tests/class_design_tests.cpp) shows both direct
members and a cohesive private state group.

## MDL-002 / MDL-003 — State Transitions, Snapshots And Concurrency

Separate immutable configuration, borrowed dependencies, owned resources and
derived data from mutable runtime state when their lifecycles actually differ.
Design state transitions around valid preconditions and postconditions; a
snapshot is a copy of the documented view, not necessarily a copy of all
internal fields. Do not expose mutable references to protected state. For
reset, restore, move, replacement and serialization, validate the entire
candidate before publication; only use `m_state = {}` when the default is a
valid transition, owned resources have the intended lifetime and the operation
is protected by the proper synchronization. Use explicit versioned DTOs at
serialization boundaries. Do not include locks, callbacks, caches or raw
addresses unless explicitly represented by the external contract.

Prefer thread confinement when practical. Otherwise keep a lock near the
invariant it protects, define lock ownership/order and protect the compound
read/change/publish operation. A mutex-protected copy must take the same lock as
updates. Atomics are suitable for independent scalar state or a deliberately
proved publication protocol, not as a substitute for one compound invariant.
For immutable snapshots, prove publication and old-reader lifetimes. Adopt
lock-free designs only with a real need and proof of progress, memory ordering,
reclamation and shutdown. Test denial and contested transitions; use an
appropriate race detector when offered by the toolchain. See
[SAFE-006 and SAFE-019](SAFETY_AND_LIFETIME.md).

## MDL-005 — Lifetime, Resource Order And Shutdown

Declare resources before workers and callbacks that need them when reverse
destruction is part of the proof. Determine who requests stop, who wakes
blocked operations, who joins, and what may still be called during teardown.
If multiple workers stop through a shared protocol, request cancellation for
all before joining when necessary; not every resource responds to cancellation.
Do not hold a lock required by a worker while joining it. Make teardown
observable in a test. Grouping and RAII do not prove shutdown ordering by
themselves. Review exception paths after partial initialization, and make
copy/move appropriate to ownership and the moved-from contract.
[Initialization order is declaration order](https://eel.is/c++draft/class.base.init),
not the punctuation or ordering of the initializer list.

## MDL-007 — Layout Decisions Are Target Decisions

A nested group may introduce independent alignment and tail padding. Compare
flat and grouped types with `sizeof`, `alignof` and representation traits on
each supported ABI; check `offsetof` only where its required guarantees apply.
Measure real access order, working set and contention before choosing AoS,
SoA, AoSoA or hot/cold splits. Investigate false sharing with a representative
concurrent workload, not a guessed cache-line constant. Consider EBO or
`[[no_unique_address]]` only for intentional empty state and verify toolchain,
address and ABI consequences; do not assume storage overlap or a universal
size. Standard layout, triviality, aggregation and portable wire encoding
are distinct properties. The native fixture reports target sizes without
assuming either representation is universally smaller.

## MDL-001 / MDL-002 — Aggregates, Defaults And Designated Initialization

Use an aggregate for a transparent record, DTO, or metadata entry when its
public members need not enforce a hidden invariant. In C++20 and later, an
aggregate class has no user-declared or inherited constructors, no private or
protected direct non-static data members, no virtual functions, and no virtual,
private or protected base classes. Default member initializers and `final`
do not by themselves prevent aggregate status. Even a user-declared
`Point() = default;` prevents aggregate status in C++20 and later.

Prefer named C++20 designated initializers for nontrivial records. Designators
must name direct non-static members in declaration order; they cannot be mixed
with positional initializers in the same initializer list. Omitted members use
their default member initializer, if present, or the language's aggregate
initialization rules. Required reference members cannot simply be omitted.
Do not rely on omission for required domain values; validate or require construction.
Default initialization of a scalar enum member without an initializer can leave
it without a usable value. A zero-initialized enum is not necessarily a valid
enumerator. Use a named, meaningful state or require a valid input.

## MDL-003 / MDL-004 — Semantic Composition And Strong Values

**Before:** independent optional fields can disagree; zero encodes absence.

```cpp
struct Descriptor final {
    std::string_view key;
    Relation relation;
    std::string_view columns;
    unsigned introduced{9};
    std::string_view revisedColumns{};
    unsigned revisedVersion{};
    std::string_view latestColumns{};
    unsigned latestVersion{};
};
```

**After:** the following C++20 metadata example uses a documented 32-bit
version format, literal-backed text and a named invalid default for required
relation data. These are passive records at the validation boundary, not
validated domain objects. The complete executable example is in
[tests/data_modeling_tests.cpp](../../tests/data_modeling_tests.cpp).

```cpp
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <string_view>
#include <type_traits>

enum class Relation { Unspecified, Table, View };

struct SchemaVersion final {
    std::uint32_t value{};
};

struct Revision final {
    std::string_view columns{};
    SchemaVersion version{};
};

struct Descriptor final {
    std::string_view key{};
    Relation relation{Relation::Unspecified};
    std::string_view columns{};
    SchemaVersion introduced{9};
    std::optional<Revision> revised{};
    std::optional<Revision> latest{};
};

inline constexpr Descriptor users{
    .key = "users",
    .relation = Relation::Table,
    .columns = "id, name",
    .introduced = SchemaVersion{9},
    .revised = Revision{
        .columns = "id, name, email",
        .version = SchemaVersion{10}
    },
    .latest = Revision{
        .columns = "id, name, email, status",
        .version = SchemaVersion{11}
    }
};
static_assert(std::is_aggregate_v<Descriptor>);
```

`Revision` groups columns and their version; `std::nullopt` means no revision.
It does not imply a failed operation. `std::expected<T, E>` models failure;
`std::variant` models exclusive alternatives. Optional storage may increase
size; it normally stores the value inline and does not itself allocate.
Do not introduce an optional merely to conceal a missing required value.
Convert legacy sentinel encodings at the boundary instead of silently changing
an existing database or wire format.

`SchemaVersion` here is a distinct aggregate type, not an invariant-enforcing
strong value. It still permits zero. If every instance must be positive, use
a private representation and checked factory (API-009). For example, in C++23:

```cpp
#include <cstdint>
#include <expected>

enum class VersionError { Zero };

class PositiveVersion final {
public:
    [[nodiscard]] static constexpr auto make(std::uint32_t value) noexcept
        -> std::expected<PositiveVersion, VersionError>
    {
        if (value == 0) {
            return std::unexpected{VersionError::Zero};
        }
        return PositiveVersion{value};
    }

    [[nodiscard]] constexpr std::uint32_t value() const noexcept
    {
        return m_value;
    }

private:
    explicit constexpr PositiveVersion(std::uint32_t value) noexcept
        : m_value{value}
    {}

    std::uint32_t m_value;
};

static_assert(!PositiveVersion::make(0).has_value());
static_assert(PositiveVersion::make(9)->value() == 9);
```

Do not equate an unsigned type with safety: subtraction can wrap, narrowing
can truncate, and mixed signedness can change comparison behavior. Choose
fixed-width types when exact numeric width is part of the contract; use a
suitable ordinary integer or size type otherwise. Use distinct semantic types
only when distinction reduces actual errors.

## MDL-005 — Ownership And Value Semantics

Use `std::string_view` only when backing storage outlives every use, including
copies, moves and deferred operations. String literals in the constant example
have static storage duration; a temporary `std::string` does not. Use owning
`std::string` for dynamically sourced data if borrowed lifetime is not proven.
Prefer Rule of Zero; if custom special members are needed, prove that copy,
move, assignment and moved-from state preserve the promised invariant.

## MDL-006 — Compile-Time Architectural Enforcement

`static_assert` enforces a constant Boolean condition with no runtime check.
`std::is_aggregate_v<T>` (C++17) tests the type's aggregate property, not its
value validity, layout, lifetime or allocation behavior. Use it only when an
API or consumer actually depends on aggregate initialization. A message can
explain why the guarantee matters.

```cpp
static_assert(std::is_aggregate_v<Descriptor>,
              "Metadata must support designated initialization.");

constexpr bool valid(const Descriptor& descriptor) noexcept
{
    if (descriptor.key.empty() || descriptor.columns.empty() ||
        (descriptor.relation != Relation::Table &&
         descriptor.relation != Relation::View) ||
        descriptor.introduced.value == 0) {
        return false;
    }
    auto previous = descriptor.introduced.value;
    for (const auto* revision : {&descriptor.revised, &descriptor.latest}) {
        if (revision->has_value()) {
            const auto& item = revision->value();
            if (item.columns.empty() || item.version.value <= previous) {
                return false;
            }
            previous = item.version.value;
        }
    }
    return true;
}

static_assert(valid(users));
static_assert(!valid(Descriptor{}));
```

The illustrated
ordering rule permits either revision to be absent; real domains must specify
their own chronology, defaults and required relationships. A `constexpr`
function may also run at runtime. A `consteval` function requires immediate
evaluation and can construct or reject static metadata, but is not runtime
input validation. Reject invalid external data with typed errors before it
enters the invariant-bearing domain.

Constrain a generic API only by properties it really uses. For example, a
consumer that requires aggregate construction and trivial byte copying can use:

```cpp
template<typename T>
concept PassiveData =
    std::is_aggregate_v<T> &&
    std::is_trivially_copyable_v<T> &&
    std::is_standard_layout_v<T>;

struct Coordinate final {
    double x{};
    double y{};
    double z{};
};

static_assert(PassiveData<Coordinate>);
```

The name does not imply semantic purity, absence of pointers, a stable ABI,
or permission to serialize bytes. Prefer narrower constraints if the consumer
does not need all three properties. `std::is_final_v`,
`std::is_trivially_destructible_v` and `std::is_nothrow_move_constructible_v`
are also useful when tied to a concrete consumer contract. Do not impose the
`PassiveData` concept on all aggregates or domain models.

## MDL-007 — Layout, ABI And Performance

Measure `sizeof`, `alignof`, padding and representative access patterns on
supported targets; do not assume optional or composition reduces size.
Trivial copying is not portable serialization: padding, endianness, ABI,
pointer values and representation differ. Use explicit format encoders and
decoders, and test the exact ABI contract only where it is required.
See [PERFORMANCE.md](PERFORMANCE.md) for evidence-driven tradeoffs.

## MDL-008 — Reflection And Verification

Use C++26 static reflection for real metadata or structural introspection
needs only after checking the actual compiler and standard-library support
and the project's feature policy. Do not use a language-mode flag as proof.
Prefer explicit tables and traits when simpler; keep a tested portable
fallback if required. Reflection does not validate domain meaning or lifetime.

Verify positive aggregate initialization and absent/present revisions,
negative aggregate traits after a constructor is introduced, invalid
constant values, invalid runtime values, and strong-type misuse. For stored
borrowed views, test lifetime/invalidation paths where relevant; for layout
contracts, test supported targets. The executable fixture is a C++20/23
baseline compiled using the project's C++26 mode; it is not evidence of
reflection support or every production ABI.

Related: [API_DESIGN.md](API_DESIGN.md), [SYNTAX_AND_STYLE.md](SYNTAX_AND_STYLE.md),
[SAFETY_AND_LIFETIME.md](SAFETY_AND_LIFETIME.md),
[CPP20_26_FEATURES.md](CPP20_26_FEATURES.md).
