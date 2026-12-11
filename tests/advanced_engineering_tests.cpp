#include <array>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <expected>
#include <future>
#include <limits>
#include <memory_resource>
#include <mutex>
#include <new>
#include <optional>
#include <random>
#include <thread>
#include <vector>

namespace {

class Queue final {
public:
    [[nodiscard]] auto push(int value) -> bool
    {
        const std::scoped_lock lock{m_mutex};
        if (m_values.size() == 2) {
            return false;
        }
        m_values.push_back(value);
        m_ready.notify_one();
        return true;
    }

    [[nodiscard]] auto pop(std::stop_token stop) -> std::optional<int>
    {
        std::unique_lock lock{m_mutex};
        if (!m_ready.wait(lock, stop, [this] {
                return !m_values.empty();
            })) {
            return std::nullopt;
        }
        const auto result = m_values.front();
        m_values.pop_front();
        return result;
    }

private:
    std::mutex m_mutex;
    std::condition_variable_any m_ready;
    std::deque<int> m_values;
};

[[nodiscard]] auto verifyQueue() -> bool
{
    Queue queue;
    if (!queue.push(1) || !queue.push(2) || queue.push(3) || queue.pop({}) != 1 ||
        queue.pop({}) != 2) {
        return false;
    }

    std::promise<std::optional<int>> completion;
    auto future = completion.get_future();
    std::jthread worker{[&](std::stop_token stop) {
        completion.set_value(queue.pop(stop));
    }};
    worker.request_stop();
    return !future.get().has_value();
}

[[nodiscard]] auto verifyPublication() -> bool
{
    int payload{};
    std::atomic<bool> published{false};
    std::jthread producer{[&] {
        payload = 42;
        published.store(true, std::memory_order_release);
        published.notify_one();
    }};
    published.wait(false, std::memory_order_acquire);
    return payload == 42;
}

[[nodiscard]] auto verifyResource() -> bool
{
    alignas(std::max_align_t) std::array<std::byte, 512> storage{};
    std::pmr::monotonic_buffer_resource arena{
        storage.data(), storage.size(), std::pmr::null_memory_resource()};
    std::pmr::vector<int> values{&arena};
    values.push_back(42);
    try {
        values.reserve(1024);
    } catch (const std::bad_alloc&) {
        return values.size() == 1 && values[0] == 42;
    }
    return false;
}

enum class OffsetError {
    OutOfBounds,
    Overflow
};

[[nodiscard]] auto offset(
    std::size_t row,
    std::size_t column,
    std::size_t rows,
    std::size_t columns) -> std::expected<std::size_t, OffsetError>
{
    if (row >= rows || column >= columns) {
        return std::unexpected(OffsetError::OutOfBounds);
    }
    if (row > (std::numeric_limits<std::size_t>::max() - column) / columns) {
        return std::unexpected(OffsetError::Overflow);
    }
    return row * columns + column;
}

[[nodiscard]] auto verifyOffsets() -> bool
{
    std::mt19937 generator{42};
    std::uniform_int_distribution<unsigned> small{0, 32};
    for (int trial = 0; trial < 4096; ++trial) {
        const auto row = small(generator);
        const auto column = small(generator);
        const auto rows = small(generator);
        const auto columns = small(generator);
        const auto result = offset(row, column, rows, columns);
        if (row < rows && column < columns) {
            if (!result || *result != row * columns + column) {
                return false;
            }
        } else if (result || result.error() != OffsetError::OutOfBounds) {
            return false;
        }
    }
    constexpr auto maximum = std::numeric_limits<std::size_t>::max();
    const auto overflow = offset(maximum - 1, 1, maximum, 2);
    return !overflow && overflow.error() == OffsetError::Overflow;
}

}

auto main() -> int
{
    return verifyQueue() && verifyPublication() && verifyResource() && verifyOffsets() ? 0 : 1;
}
