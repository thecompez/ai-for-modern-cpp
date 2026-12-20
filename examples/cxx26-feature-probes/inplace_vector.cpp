#include <version>

import std;

#if !defined(__cpp_lib_inplace_vector) || __cpp_lib_inplace_vector < 202310L
#error "Selected standard library does not advertise C++26 inplace_vector"
#endif

int main()
{
    std::inplace_vector<int, 3> values {1, 2, 3};
    return values.size() == 3 ? 0 : 1;
}
