#include <vector>

auto main() -> int
{
    std::vector<int> values{42};
    const auto* stale = values.data();
    values.reserve(1024);
    return *stale; // Intentional isolated sanitizer negative fixture.
}
