export module aimcpp.std_probe:values;

import std;

export namespace aimcpp::std_probe {

/// Return the reproducible, unsorted input for this qualification.
[[nodiscard]] std::vector<int> sourceValues()
{
    return {5, 3, 1, 4, 2};
}

} // namespace aimcpp::std_probe
