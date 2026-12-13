#include <array>
#include <bitset>
#include <cstddef>
#include <deque>
#include <forward_list>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <memory_resource>
#include <queue>
#include <set>
#include <span>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

auto sequence() -> bool
{
    std::array<int, 0> empty{};
    std::array<int, 3> fixed{1, 2, 3};
    std::vector<int> values;
    values.reserve(4);
    if (!empty.empty() || !values.empty() || fixed.size() != 3) {
        return false;
    }
    values.push_back(1);
    const auto* first = std::addressof(values.front());
    values.push_back(2);
    if (first != std::addressof(values.front()) || *first != 1) {
        return false;
    }
    const auto tail = values.erase(values.begin());
    if (tail == values.end() || *tail != 2) {
        return false;
    }

    std::deque<int> deque{2};
    const auto* kept = std::addressof(deque.front());
    deque.push_front(1);
    deque.push_back(3);
    if (*kept != 2 || kept != std::addressof(deque[1])) {
        return false;
    }

    std::list<int> source{4, 5};
    std::list<int> destination{3};
    const auto* moved = std::addressof(source.front());
    destination.splice(destination.end(), source, source.begin());
    if (source.front() != 5 || destination.back() != 4 ||
        moved != std::addressof(destination.back())) {
        return false;
    }
    std::forward_list<int> singly{2};
    const auto* survivor = std::addressof(singly.front());
    singly.insert_after(singly.before_begin(), 1);
    singly.erase_after(singly.before_begin());
    return survivor == std::addressof(singly.front()) && *survivor == 2;
}

auto associative() -> bool
{
    std::map<int, int> ordered{{2, 20}, {1, 10}};
    const auto* survivor = std::addressof(ordered.begin()->second);
    ordered.try_emplace(3, 30);
    ordered.erase(2);
    if (ordered.contains(9) || ordered.size() != 2 || ordered.begin()->first != 1 ||
        survivor != std::addressof(ordered.at(1))) {
        return false;
    }
    std::multimap<int, int> multiple{{1, 10}, {1, 11}};
    std::set<int> unique{1, 1, 2};
    std::multiset<int> repeated{1, 1, 2};
    std::unordered_map<int, int> hashed{{1, 10}};
    const auto* mapped = std::addressof(hashed.at(1));
    hashed.reserve(128);
    hashed.try_emplace(2, 20);
    std::unordered_multimap<int, int> hash_multiple{{1, 10}, {1, 11}};
    std::unordered_set<int> hash_unique{1, 1, 2};
    std::unordered_multiset<int> hash_repeated{1, 1, 2};
    return multiple.count(1) == 2 && unique.size() == 2 && repeated.count(1) == 2 &&
           mapped == std::addressof(hashed.at(1)) && *mapped == 10 && hash_multiple.count(1) == 2 &&
           hash_unique.size() == 2 && hash_repeated.count(1) == 2;
}

auto adaptorsAndViews() -> bool
{
    std::stack<int> lifo;
    std::queue<int> fifo;
    std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;
    for (const int value : {3, 1, 2}) {
        lifo.push(value);
        fifo.push(value);
        min_heap.push(value);
    }
    if (lifo.top() != 2 || fifo.front() != 3 || min_heap.top() != 1) {
        return false;
    }
    lifo.pop();
    fifo.pop();
    min_heap.pop();
    std::array<int, 3> data{1, 2, 3};
    const std::span<const int> view{data};
    std::vector<bool> flags{false, true};
    flags[0] = true;
    std::bitset<8> bits;
    bits.set(7);
    const std::string owned{"a\0b", 3};
    const std::string_view text{owned};
    return lifo.top() == 1 && fifo.front() == 1 && min_heap.top() == 2 &&
           view.subspan(1, 2).back() == 3 && flags[0] && bits.test(7) && text.size() == 3 &&
           text[1] == '\0';
}

auto boundedResource() -> bool
{
    alignas(std::max_align_t) std::array<std::byte, 128> storage{};
    std::pmr::monotonic_buffer_resource resource{
        storage.data(), storage.size(), std::pmr::null_memory_resource()};
    std::pmr::vector<int> values{&resource};
    values.reserve(4);
    values.push_back(7);
    try {
        values.reserve(1024);
        return false;
    } catch (const std::bad_alloc&) {
        return values.size() == 1 && values.front() == 7;
    }
}

}

auto main() -> int
{
    return sequence() && associative() && adaptorsAndViews() && boundedResource() ? 0 : 1;
}
