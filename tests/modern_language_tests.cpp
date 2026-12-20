#include <algorithm>
#include <array>
#include <atomic>
#include <compare>
#include <concepts>
#include <cstddef>
#include <memory>
#include <mutex>
#include <print>
#include <ranges>
#include <type_traits>
#include <utility>

namespace {

enum class Mode {
    Read,
    Write
};

constexpr Mode defaultMode() noexcept
{
    using enum Mode;
    return Read;
}

template <typename T>
inline constexpr auto elementBytes = sizeof(T);

template <typename T>
concept Sized = requires(const T& value) {
    { value.size() } -> std::same_as<std::size_t>;
};

template <Sized T>
constexpr std::size_t count(const T& value) noexcept(noexcept(value.size()))
{
    return value.size();
}

struct Position final {
    int x{};
    int y{};

    auto operator<=>(const Position&) const = default;
};

consteval int positive(int value)
{
    if (value <= 0) {
        throw "Expected positive constant.";
    }
    return value;
}

constinit int runtimeCounter = 0;

constexpr bool verifyDecomposition()
{
    Position position{.x = 1, .y = 2};
    auto& [x, y] = position;
    x += y;
    return position.x == 3 && position.y == 2;
}

constexpr bool verifyProjection()
{
    constexpr std::array positions{Position{1, 2}, Position{3, 4}};
    const auto found = std::ranges::find(positions, 3, &Position::x);
    return found != positions.end() && found->y == 4;
}

static_assert(defaultMode() == Mode::Read);
static_assert(elementBytes<int> == sizeof(int));
static_assert(Sized<std::array<int, 2>>);
static_assert(!Sized<int>);
static_assert(count(std::array{1, 2}) == 2);
static_assert(noexcept(count(std::array{1, 2})));
static_assert(Position{1, 2} == Position{1, 2});
static_assert(Position{1, 2} < Position{2, 0});
static_assert(std::is_aggregate_v<Position>);
static_assert(positive(3) == 3);
static_assert(verifyDecomposition());
static_assert(verifyProjection());

} // namespace

int main()
{
    ++runtimeCounter;
    const auto initial = std::make_shared<const Position>(Position{.x = 3, .y = 4});
#if defined(AIMCPP_HAS_ATOMIC_SHARED_PTR) && !defined(AIMCPP_FORCE_MUTEX_FALLBACK) &&                        \
    defined(__cpp_lib_atomic_shared_ptr) && __cpp_lib_atomic_shared_ptr >= 201711L
    std::atomic<std::shared_ptr<const Position>> published{initial};
    const auto snapshot = published.load(std::memory_order_acquire);
    std::println("atomic shared_ptr: verified");
#else
    // Keep every access to the shared pointer under the same mutex.
    std::mutex mutex;
    std::shared_ptr<const Position> published;
    {
        const std::lock_guard lock{mutex};
        published = initial;
    }
    const auto snapshot = [&] {
        const std::lock_guard lock{mutex};
        return published;
    }();
    std::println(
        "atomic shared_ptr: NOT VERIFIED (unavailable or deliberately disabled); mutex fallback verified");
#endif
    if (!snapshot || snapshot->x != 3 || runtimeCounter != 1) {
        return 1;
    }
    return 0;
}
