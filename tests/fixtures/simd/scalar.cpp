#include "kernels.hpp"

#include <stdexcept>

namespace simd_reference {

#if defined(AIMCPP_SCALAR_BASELINE)
void scalarAdd(std::span<Element> dst, std::span<const Element> a, std::span<const Element> b)
#else
void autoAdd(std::span<Element> dst, std::span<const Element> a, std::span<const Element> b)
#endif
{
    if (dst.size() != a.size() || dst.size() != b.size()) {
        throw std::invalid_argument("SIMD size mismatch");
    }

    for (std::size_t i = 0; i < dst.size(); ++i) {
        dst[i] = a[i] + b[i];
    }
}

}
