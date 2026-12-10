#include "fixtures/simd/kernels.hpp"

#include <algorithm>
#include <limits>
#include <print>
#include <random>
#include <stdexcept>
#include <vector>

namespace {

using simd_reference::Element;

using Kernel = decltype(&simd_reference::vectorAdd);

[[nodiscard]] bool verify(Kernel kernel, std::size_t count)
{
    constexpr Element sentinel = 0xdeadbeefU;
    std::mt19937 random{42};
    std::vector<Element> a(count + 2);
    std::vector<Element> b(count + 2);
    std::vector<Element> output(count + 2, sentinel);
    std::vector<Element> expected(count);

    for (std::size_t i = 0; i < count; ++i) {
        a[i + 1] = i % 3 == 0 ? std::numeric_limits<Element>::max() : random();
        b[i + 1] = i % 3 == 0 ? 1U : random();
        expected[i] = a[i + 1] + b[i + 1];
    }

    const auto lhs = std::span{a}.subspan(1, count);
    const auto rhs = std::span{b}.subspan(1, count);
    const auto dst = std::span{output}.subspan(1, count);

    kernel(dst, lhs, rhs);
    if (!std::ranges::equal(dst, expected) || output.front() != sentinel ||
        output.back() != sentinel) {
        std::println(
            stderr,
            "disjoint: count={} got={} expected={} guards={} {}",
            count,
            count ? dst[0] : 0U,
            count ? expected[0] : 0U,
            output.front(),
            output.back());
        return false;
    }

    kernel(lhs, lhs, rhs);
    if (!std::ranges::equal(lhs, expected)) {
        std::println(stderr, "lhs alias mismatch");
        return false;
    }

    for (std::size_t i = 0; i < count; ++i) {
        expected[i] = lhs[i] + rhs[i];
    }
    kernel(rhs, lhs, rhs);
    if (!std::ranges::equal(rhs, expected)) {
        std::println(stderr, "rhs alias mismatch");
        return false;
    }

    if (count != 0) {
        try {
            kernel(dst.first(count - 1), lhs, rhs);
            return false;
        } catch (const std::invalid_argument&) {
        }
    }
    return true;
}

}

int main()
{
    const auto width = simd_reference::vectorWidth();
    for (const auto kernel :
         {simd_reference::scalarAdd, simd_reference::autoAdd, simd_reference::vectorAdd}) {
        for (std::size_t count = 0; count <= 2 * width + 3; ++count) {
            if (!verify(kernel, count)) {
                std::println(stderr, "SIMD correctness failed at length {}", count);
                return 1;
            }
        }
        for (const auto count : {std::size_t{257}, std::size_t{4099}}) {
            if (!verify(kernel, count)) {
                std::println(stderr, "SIMD correctness failed at length {}", count);
                return 1;
            }
        }
    }

    std::println("SIMD backend: {}; lanes: {}", simd_reference::backend(), width);
    return 0;
}
