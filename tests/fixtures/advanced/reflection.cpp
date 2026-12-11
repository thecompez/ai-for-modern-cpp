#include <meta>

#if !defined(__cpp_impl_reflection) || __cpp_impl_reflection < 202506L
#error "Standard language reflection not advertised"
#endif
#if !defined(__cpp_lib_reflection) || __cpp_lib_reflection < 202506L
#error "Standard reflection library not advertised"
#endif

static_assert(std::meta::is_type(^^int));

auto main() -> int
{
    return 0;
}
