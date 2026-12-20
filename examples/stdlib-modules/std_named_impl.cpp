module;

#include <cassert>

module aimcpp.std_probe;

import std;

namespace aimcpp::std_probe {

std::vector<int> sortedValues()
{
    auto values = sourceValues();
    std::ranges::sort(values);
    assert(std::ranges::is_sorted(values));
    return values;
}

} // namespace aimcpp::std_probe
