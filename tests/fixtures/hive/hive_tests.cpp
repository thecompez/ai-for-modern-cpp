#include <cstddef>
#include <iterator>
#include <memory>
#include <list>
#include <print>
#include <ranges>
#include <algorithm>

#if defined(AIMCPP_USE_HIVE)
#include <hive>
#endif

namespace {

struct Record final {
    explicit Record(int id) noexcept : id{id}
    {
        ++live;
    }

    ~Record()
    {
        --live;
    }

    Record(const Record&) = delete;
    Record& operator=(const Record&) = delete;
    Record(Record&&) = delete;
    Record& operator=(Record&&) = delete;

    int id{};
    static inline int live{};
};

#if defined(AIMCPP_USE_HIVE)
using Storage = std::hive<Record>;
#else
using Storage = std::list<Record>;
#endif

template <typename Container>
[[nodiscard]] auto insertRecord(Container& storage, int id)
{
#if defined(AIMCPP_USE_HIVE)
    return storage.emplace(id);
#else
    return storage.emplace(storage.end(), id);
#endif
}

[[nodiscard]] bool verify()
{
    Storage storage;
    static_assert(std::bidirectional_iterator<Storage::iterator>);
    const auto first = insertRecord(storage, 1);
    const auto removed = insertRecord(storage, 2);
    const auto last = insertRecord(storage, 3);
    auto* const firstAddress = std::addressof(*first);
    auto* const lastAddress = std::addressof(*last);

    for (int id = 4; id < 516; ++id) {
        (void)insertRecord(storage, id);
    }

    storage.erase(removed);
    (void)insertRecord(storage, 900);
    if (storage.size() != 515 || Record::live != 515 || std::addressof(*first) != firstAddress ||
        std::addressof(*last) != lastAddress || first->id != 1 || last->id != 3) {
        return false;
    }

#if defined(AIMCPP_USE_HIVE)
    storage.reserve(storage.size() + 1024);
    storage.trim_capacity();
    if (storage.get_iterator(firstAddress) != first || storage.get_iterator(lastAddress) != last) {
        return false;
    }
#endif

    // Verify membership rather than insertion order; a hive can reuse holes.
    for (int id = 1; id < 516; ++id) {
        const auto count = std::ranges::count(storage, id, &Record::id);
        if (count != (id == 2 ? 0 : 1)) {
            return false;
        }
    }
    if (std::ranges::count(storage, 900, &Record::id) != 1 ||
        std::ranges::distance(storage) != 515) {
        return false;
    }

    storage.clear();
    return storage.empty() && Record::live == 0;
}

}

int main()
{
    if (!verify()) {
        return 1;
    }
#if defined(AIMCPP_USE_HIVE)
    std::println("hive backend: standard API verified for the exercised contract");
#else
    std::println("hive backend: std::list fallback; std::hive NOT VERIFIED or disabled");
#endif
    return Record::live != 0;
}
