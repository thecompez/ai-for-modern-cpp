#include "kernels.hpp"

#include <stdexcept>

#if defined(AIMCPP_USE_SIMD)
#include <simd>
#endif

namespace simd_reference {

void vectorAdd(std::span<Element> dst, std::span<const Element> a, std::span<const Element> b)
{
    if (dst.size() != a.size() || dst.size() != b.size()) {
        throw std::invalid_argument("SIMD size mismatch");
    }

#if defined(AIMCPP_USE_SIMD)
    using Vector = std::simd::vec<Element>;
    constexpr auto width = static_cast<std::size_t>(Vector::size());

    std::size_t i{};
    for (; dst.size() - i >= width; i += width) {
        const auto lhs = std::simd::unchecked_load<Vector>(a.subspan(i, width));
        const auto rhs = std::simd::unchecked_load<Vector>(b.subspan(i, width));
        std::simd::unchecked_store(lhs + rhs, dst.subspan(i, width));
    }

    // A scalar tail is portable even on incomplete SIMD implementations.
    for (; i < dst.size(); ++i) {
        dst[i] = a[i] + b[i];
    }
#else
    autoAdd(dst, a, b);
#endif
}

auto vectorWidth() noexcept -> std::size_t
{
#if defined(AIMCPP_USE_SIMD)
    return std::simd::vec<Element>::size();
#else
    return 1;
#endif
}

auto backend() noexcept -> const char*
{
#if defined(AIMCPP_SIMD_STANDARD)
    return "standard SIMD (feature macro and compile/link verified)";
#elif defined(AIMCPP_USE_SIMD)
    return "preview SIMD (compile/link verified; standard macro absent or insufficient)";
#else
    return "scalar fallback (explicit SIMD NOT VERIFIED or deliberately disabled)";
#endif
}

}
