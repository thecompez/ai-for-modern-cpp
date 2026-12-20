#include <vector>

import aimcpp.std_probe;

int main()
{
    const std::vector<int> expected{1, 2, 3, 4, 5};
    return aimcpp::std_probe::sortedValues() == expected &&
        aimcpp::std_probe::sourceValues().front() == 5 ? 0 : 1;
}
