#include "result_bridge.hpp"

import qt.probe.core;

int ResultBridge::value() const
{
    return probe::median();
}
