#include <linalg>
#include <mdspan>

#if !defined(__cpp_lib_linalg) || __cpp_lib_linalg < 202311L
#error "Standard linalg not advertised"
#endif

auto main() -> int
{
    double data[]{1.0, 2.0, 3.0};
    const std::mdspan view{data, std::extents<std::size_t, 3>{}};
    std::linalg::scale(2.0, view);
    return data[0] == 2.0 && data[1] == 4.0 && data[2] == 6.0 ? 0 : 1;
}
