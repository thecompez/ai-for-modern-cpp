#include <cassert>
#include <version>

import std;

#ifndef __cpp_lib_print
#error This probe requires the C++23 print library facility.
#endif

int main()
{
    assert(std::string_view{"native"}.size() == 6);
    return __cpp_lib_print >= 202207L ? 0 : 1;
}
