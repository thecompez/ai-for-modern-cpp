export module aimcpp.std_probe;

import std;
export import :values;

export namespace aimcpp::std_probe {

/// Return the fixture values in ascending order.
[[nodiscard]] std::vector<int> sortedValues();

} // namespace aimcpp::std_probe
