module qt.probe.core;

import std;

namespace probe {

int median()
{
    std::array values {5, 3, 1, 4, 2};
    std::ranges::sort(values);
    return values[values.size() / 2];
}

}
