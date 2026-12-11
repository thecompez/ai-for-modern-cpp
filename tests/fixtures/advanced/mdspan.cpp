#include <mdspan>

#if !defined(__cpp_lib_mdspan) || __cpp_lib_mdspan < 202207L
#error "Standard mdspan not advertised"
#endif

auto main() -> int
{
    int values[]{1, 2, 3, 4, 5, 6};
    const std::mdspan view{values, std::extents<std::size_t, 2, 3>{}};
    return view.extent(0) == 2 && view.extent(1) == 3 && view[1, 2] == 6 ? 0 : 1;
}
