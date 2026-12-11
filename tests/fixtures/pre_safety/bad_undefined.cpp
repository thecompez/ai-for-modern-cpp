#include <limits>

auto main() -> int
{
    volatile int value = std::numeric_limits<int>::max();
    return value + 1; // Intentional isolated sanitizer negative fixture.
}
