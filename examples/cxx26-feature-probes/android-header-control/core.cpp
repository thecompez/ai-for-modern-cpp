module;

#include <algorithm>
#include <array>

module android.probe.core;

namespace android::probe {

int controlMedian()
{
    std::array values {3, 1, 2};
    std::ranges::sort(values);
    return values[1];
}

}
