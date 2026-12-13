#include <flat_set>

#if !defined(__cpp_lib_flat_set) || __cpp_lib_flat_set < 202207L
#error Required flat_set unavailable
#endif

auto main() -> int
{
    std::flat_set<int> unique{2, 1, 1};
    std::flat_multiset<int> multi{2, 1, 1};
    unique.insert(3);
    unique.erase(2);
    return unique.size() == 2 && *unique.begin() == 1 && unique.contains(3) && multi.count(1) == 2
               ? 0
               : 1;
}
