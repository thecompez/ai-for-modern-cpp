module starter.core;

import std;

namespace starter {

std::vector<int> sortedValues(std::vector<int> values)
{
    std::ranges::sort(values);
    return values;
}

}
