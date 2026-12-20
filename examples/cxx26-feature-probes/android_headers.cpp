#include <algorithm>
#include <vector>

static_assert(__cplusplus > 202302L, "The Android compiler must advertise a post-C++23 language mode");

int main()
{
    std::vector values {3, 1, 2};
    std::ranges::sort(values);
    return values == std::vector{1, 2, 3} ? 0 : 1;
}
