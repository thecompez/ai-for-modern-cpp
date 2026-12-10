# Modern Data Modeling And Compile-Time Architectural Enforcement

Canonical rules: MDL-001 through MDL-008 in [CPP_ENGINEERING.md](../policy/CPP_ENGINEERING.md).
Apply API-009, SYN-002, SYN-016, SAFE-002 and the feature gates as well.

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
