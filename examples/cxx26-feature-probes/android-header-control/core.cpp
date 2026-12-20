module;

#if !AIMCPP_PROBE_IMPORT_STD
#include <algorithm>
#include <array>
#endif

module android.probe.core;

#if AIMCPP_PROBE_IMPORT_STD
import std;
#endif

namespace android::probe {

int controlMedian()
{
    std::array values {3, 1, 2};
    std::ranges::sort(values);
    return values[1];
}

}
