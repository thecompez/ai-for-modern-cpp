#include "kernels.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <print>
#include <vector>

int main()
{
    using simd_reference::Element;
    using Kernel = decltype(&simd_reference::vectorAdd);
    using Clock = std::chrono::steady_clock;

    constexpr std::array<Kernel, 3> kernels{
        simd_reference::scalarAdd, simd_reference::autoAdd, simd_reference::vectorAdd};
    constexpr std::array names{"scalar-source", "auto-vectorization", "explicit-or-fallback"};
    std::println(
        "Backend: {}; lanes: {}", simd_reference::backend(), simd_reference::vectorWidth());

    for (const auto count : {std::size_t{4099}, std::size_t{1048579}}) {
        std::vector<Element> a(count);
        std::vector<Element> b(count);
        std::vector<Element> dst(count);
        std::vector<Element> expected(count);
        for (std::size_t i = 0; i < count; ++i) {
            a[i] = static_cast<Element>(i * 17U);
            b[i] = static_cast<Element>(i * 31U + 7U);
            expected[i] = a[i] + b[i];
        }

        std::array<std::array<double, 9>, 3> samples{};
        for (std::size_t sample = 0; sample < 10; ++sample) {
            for (std::size_t offset = 0; offset < kernels.size(); ++offset) {
                const auto k = (sample + offset) % kernels.size();
                const auto start = Clock::now();
                kernels[k](dst, a, b);
                const auto elapsed = std::chrono::duration<double, std::nano>(Clock::now() - start);
                if (!std::ranges::equal(dst, expected)) {
                    return 1;
                }
                if (sample != 0) {
                    samples[k][sample - 1] = elapsed.count() / static_cast<double>(count);
                }
            }
        }

        for (std::size_t k = 0; k < kernels.size(); ++k) {
            std::ranges::sort(samples[k]);
            std::println(
                "n={} {} median={:.3f} ns/element min={:.3f} max={:.3f}",
                count,
                names[k],
                samples[k][4],
                samples[k].front(),
                samples[k].back());
        }
    }
}
