#include <flat_map>

#if !defined(__cpp_lib_flat_map) || __cpp_lib_flat_map < 202207L
#error Required flat_map unavailable
#endif

auto main() -> int
{
    std::flat_map<int, int> unique{{2, 20}, {1, 10}};
    std::flat_multimap<int, int> multi{{1, 10}, {1, 11}};
    unique.try_emplace(3, 30);
    unique.erase(2);
    return unique.size() == 2 && unique.begin()->first == 1 && unique.at(3) == 30 &&
                   !unique.contains(9) && multi.count(1) == 2
               ? 0
               : 1;
}
