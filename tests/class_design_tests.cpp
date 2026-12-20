#include "fixtures/class_design/counter.hpp"

#include <atomic>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <functional>
#include <mutex>
#include <print>
#include <thread>
#include <type_traits>
#include <utility>

namespace {

class Attempts final {
public:
    explicit constexpr Attempts(unsigned count) noexcept
        : m_count{count}
    {
    }

    [[nodiscard]] constexpr unsigned count() const noexcept
    {
        return m_count;
    }

private:
    unsigned m_count;
};

template <typename L, typename R>
constexpr auto multiply(L lhs, R rhs) -> decltype(lhs * rhs)
{
    return lhs * rhs;
}

template <typename T>
constexpr decltype(auto) identity(T& value) noexcept
{
    return (value);
}

template <typename T>
concept CanBorrow = requires(T&& value) { identity(std::forward<T>(value)); };

static_assert(Attempts{3}.count() == 3);
static_assert(std::same_as<decltype(multiply(2, 0.5)), double>);
static_assert(multiply(2, 0.5) == 1.0);
static_assert(std::same_as<decltype(identity(std::declval<int&>())), int&>);
static_assert(std::same_as<decltype(identity(std::declval<const int&>())), const int&>);
static_assert(!CanBorrow<int>);
static_assert(!std::is_copy_constructible_v<class_design::Counter>);
static_assert(!std::is_move_constructible_v<class_design::Counter>);

class Budget final {
public:
    struct Snapshot final {
        unsigned remaining;
        unsigned claimed;
        bool closed;
    };

    enum class ClaimError {
        Closed,
        Exhausted
    };

    explicit Budget(unsigned limit)
        : m_limit{limit}, m_state{.remaining = limit}
    {
    }

    [[nodiscard]] auto claim() -> std::expected<unsigned, ClaimError>
    {
        const std::scoped_lock lock{m_mutex};
        if (m_state.closed) return std::unexpected{ClaimError::Closed};
        if (m_state.remaining == 0) return std::unexpected{ClaimError::Exhausted};
        --m_state.remaining;
        return ++m_state.claimed;
    }

    void reset()
    {
        const std::scoped_lock lock{m_mutex};
        if (!m_state.closed) {
            m_state = State{.remaining = m_limit};
        }
    }

    void close()
    {
        const std::scoped_lock lock{m_mutex};
        m_state.closed = true;
    }

    [[nodiscard]] Snapshot snapshot() const;

private:
    struct State final {
        unsigned remaining;
        unsigned claimed{};
        bool closed{};
    };

    const unsigned m_limit;
    mutable std::mutex m_mutex;
    State m_state;
};

auto Budget::snapshot() const -> Snapshot
{
    const std::scoped_lock lock{m_mutex};
    return {.remaining = m_state.remaining, .claimed = m_state.claimed, .closed = m_state.closed};
}

struct ObservedResource final {
    std::atomic<bool>& finished;
    bool& destroyedAfterJoin;

    ~ObservedResource()
    {
        destroyedAfterJoin = finished.load();
    }
};

class Worker final {
public:
    // clang-format off: keep the multiline lambda in its own initializer.
    Worker(std::atomic<bool>& finished, bool& destroyedAfterJoin)
        : m_resource{finished, destroyedAfterJoin},
          m_thread{[this](std::stop_token stop) {
              while (!stop.stop_requested()) {
                  std::this_thread::yield();
              }
              m_resource.finished.store(true);
          }}
    {
    }

    // clang-format on

    Worker(const Worker&) = delete;
    Worker& operator=(const Worker&) = delete;

private:
    // The thread stops and joins before the resource it borrows is destroyed.
    ObservedResource m_resource;
    std::jthread m_thread;
};

struct Flat final {
    std::uint64_t id;
    std::uint32_t count;
    bool active;
    bool verified;
};

struct Grouped final {
    struct Identity final {
        std::uint64_t id;
        bool active;
    };

    struct Statistics final {
        std::uint32_t count;
        bool verified;
    };

    Identity identity;
    Statistics statistics;
};

static_assert(std::is_standard_layout_v<Flat>);
static_assert(std::is_standard_layout_v<Grouped>);

bool verifyBudget()
{
    constexpr auto capacity = 40U;
    Budget budget{capacity};
    constexpr auto claimCapacity = [](Budget& shared) {
        while (shared.claim()) {
        }
    };

    {
        std::jthread first{claimCapacity, std::ref(budget)};
        std::jthread second{claimCapacity, std::ref(budget)};
    }

    const auto exhausted = budget.snapshot();
    if (exhausted.remaining != 0 || exhausted.claimed != capacity || exhausted.closed) return false;

    const auto denied = budget.claim();
    if (denied || denied.error() != Budget::ClaimError::Exhausted) return false;

    budget.reset();
    const auto reset = budget.snapshot();
    if (reset.remaining != capacity || reset.claimed != 0 || reset.closed) return false;

    budget.close();
    budget.reset();
    const auto closed = budget.claim();
    return !closed && closed.error() == Budget::ClaimError::Closed && budget.snapshot().closed;
}

bool verifyWorker()
{
    std::atomic<bool> finished{};
    bool destroyedAfterJoin = false;
    {
        Worker worker{finished, destroyedAfterJoin};
    }
    return destroyedAfterJoin;
}

}

int main()
{
    auto timesTwo = [](int value) -> double {
        return multiply(value, 2.0);
    };
    static_assert(std::same_as<decltype(timesTwo(1)), double>);

    auto makeCounter = [] {
        return class_design::Counter{};
    };
    auto counter = makeCounter();
    counter.increment();

    std::println("Target layout only: Flat sizeof={} alignof={}; Grouped sizeof={} alignof={}", sizeof(Flat), alignof(Flat), sizeof(Grouped),
        alignof(Grouped));
    return counter.value() == 1 && timesTwo(3) == 6.0 && verifyBudget() && verifyWorker() ? 0 : 1;
}
