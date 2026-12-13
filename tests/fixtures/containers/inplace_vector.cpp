#include <concepts>
#include <inplace_vector>
#include <memory>
#include <new>
#include <optional>
#include <utility>

#if !defined(__cpp_lib_inplace_vector) || __cpp_lib_inplace_vector < 202406L
#error Required inplace_vector revision unavailable
#endif

namespace {

struct Tracked {
    static inline int live{};
    int value{};

    explicit Tracked(int input) : value{input}
    {
        if (input == -1) {
            throw input;
        }
        ++live;
    }

    Tracked(const Tracked&) = delete;

    Tracked(Tracked&& other) noexcept : value{std::exchange(other.value, 0)}
    {
        ++live;
    }

    ~Tracked()
    {
        --live;
    }
};

auto test() -> bool
{
    std::inplace_vector<int, 0> empty;
    if (!empty.empty() || empty.capacity() != 0 || empty.try_push_back(1)) {
        return false;
    }

    std::inplace_vector<int, 3> values;
    if (!values.empty() || values.capacity() != 3) {
        return false;
    }
    const auto first = values.try_emplace_back(7);
#if __cpp_lib_inplace_vector >= 202603L
    static_assert(std::same_as<decltype(values.try_emplace_back(7)), std::optional<int&>>);
#else
    static_assert(std::same_as<decltype(values.try_emplace_back(7)), int*>);
#endif
    if (!first || *first != 7) {
        return false;
    }
    const auto* address = std::addressof(values.front());
    values.unchecked_emplace_back(8); // size 1 < capacity 3, exclusive owner
    if (!values.try_push_back(9) || address != std::addressof(values.front()) ||
        values.try_push_back(10)) {
        return false;
    }
    try {
        values.push_back(10);
        return false;
    } catch (const std::bad_alloc&) {
        if (values.size() != 3 || values.back() != 9) {
            return false;
        }
    }

    {
        std::inplace_vector<Tracked, 1> tracked;
        try {
            tracked.try_emplace_back(-1);
            return false;
        } catch (int value) {
            if (value != -1 || !tracked.empty() || Tracked::live != 0) {
                return false;
            }
        }
        if (!tracked.try_emplace_back(42)) {
            return false;
        }
        Tracked input{23};
        if (tracked.try_push_back(std::move(input)) || input.value != 23 || tracked.size() != 1 ||
            Tracked::live != 2) {
            return false;
        }
        tracked.clear();
        if (Tracked::live != 1) {
            return false;
        }
    }
    return Tracked::live == 0;
}

}

auto main() -> int
{
    return test() ? 0 : 1;
}
