#include <version>

import std;

#ifndef __cpp_lib_inplace_vector
#error The tested library does not advertise C++26 inplace_vector.
#endif
#ifndef __cpp_lib_flat_map
#error The tested library does not advertise flat_map.
#endif

int main()
{
    std::inplace_vector<int, 3> values{3, 2, 1};
    std::ranges::sort(values);
    const std::flat_map<int, int> table{{1, 6}, {2, 5}};
    return values.front() == 1 && table.at(1) == 6 ? 0 : 1;
}
