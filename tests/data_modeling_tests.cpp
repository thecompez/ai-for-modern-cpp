#include <cstdint>
#include <expected>
#include <initializer_list>
#include <optional>
#include <string_view>
#include <type_traits>

namespace {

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
static_assert(users.revised.has_value() && users.latest.has_value());

constexpr Descriptor base{
    .key = "items",
    .relation = Relation::Table,
    .columns = "id"
};

static_assert(valid(base));
static_assert(!base.revised && !base.latest);
static_assert(base.introduced.value == 9);

constexpr Descriptor badOrder{
    .key = "items",
    .relation = Relation::Table,
    .columns = "id",
    .revised = Revision{.columns = "id, name", .version = SchemaVersion{9}}
};

constexpr Descriptor badColumns{
    .key = "items",
    .relation = Relation::Table,
    .columns = "id",
    .revised = Revision{.columns = "", .version = SchemaVersion{10}}
};

constexpr Descriptor unspecifiedRelation{
    .key = "items",
    .columns = "id"
};

constexpr Descriptor zeroVersion{
    .key = "items",
    .relation = Relation::Table,
    .columns = "id",
    .introduced = SchemaVersion{0}
};

constexpr Descriptor latestOnly{
    .key = "items",
    .relation = Relation::Table,
    .columns = "id",
    .latest = Revision{.columns = "id, name", .version = SchemaVersion{12}}
};

static_assert(!valid(badOrder));
static_assert(!valid(badColumns));
static_assert(!valid(unspecifiedRelation));
static_assert(!valid(zeroVersion));
static_assert(valid(latestOnly));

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
static_assert(PositiveVersion::make(0).error() == VersionError::Zero);
static_assert(PositiveVersion::make(9)->value() == 9);
static_assert(!std::is_default_constructible_v<PositiveVersion>);
static_assert(!std::is_constructible_v<PositiveVersion, std::uint32_t>);
static_assert(!std::is_aggregate_v<PositiveVersion>);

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

struct NonAggregate final {
    double x{};
    NonAggregate() = default;
};

static_assert(PassiveData<Coordinate>);
static_assert(!PassiveData<NonAggregate>);
static_assert(!std::is_aggregate_v<NonAggregate>);
static_assert(!PassiveData<PositiveVersion>);
static_assert(std::is_final_v<Coordinate>);

} // namespace

int main(int argc, char**)
{
    // Exercise runtime validation independently of constant expressions.
    auto descriptor = base;
    descriptor.revised = Revision{
        .columns = "id, name",
        .version = SchemaVersion{static_cast<std::uint32_t>(argc)}
    };
    const auto validVersion = argc > 9;
    if (valid(descriptor) != validVersion) {
        return 1;
    }

    auto invalid = PositiveVersion::make(0);
    auto positive = PositiveVersion::make(9);
    if (invalid || !positive) {
        return 2;
    }

    const auto copy = positive.value();
    return copy.value() == 9 ? 0 : 3;
}
