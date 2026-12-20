#include <version>

import std;

#if !defined(__cpp_impl_reflection) || __cpp_impl_reflection < 202506L
#error "Standard language reflection is not advertised"
#endif
#if !defined(__cpp_lib_reflection) || __cpp_lib_reflection < 202506L
#error "Standard reflection library is not advertised"
#endif

struct Probe
{
    int value;
};

static_assert(std::meta::is_type(^^Probe));
static_assert(std::meta::identifier_of(^^Probe::value) == std::string_view{"value"});

int main()
{
    std::println("P2996 and import std passed");
}
