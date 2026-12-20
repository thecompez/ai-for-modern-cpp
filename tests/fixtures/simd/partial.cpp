#include <cstdint>
#include <simd>
#include <span>

int main()
{
    using Element = std::uint32_t;
    using Vector = std::simd::vec<Element>;
    constexpr auto width = Vector::size();

    for (std::size_t count = 0; count < width; ++count) {
        Element input[width + 2]{};
        Element output[width + 2]{};
        Element lanes[width]{};
        for (std::size_t i = 0; i < width + 2; ++i) {
            input[i] = 0x1234'5678U;
            output[i] = 0xDEAD'BEEFU;
        }

        const auto value = std::simd::partial_load<Vector>(std::span{input}.subspan(1, count));
        std::simd::unchecked_store(value, std::span{lanes});
        std::simd::partial_store(value, std::span{output}.subspan(1, count));
        for (std::size_t i = 0; i < width; ++i) {
            if (lanes[i] != (i < count ? 0x1234'5678U : 0U)) {
                return 1;
            }
        }

        for (std::size_t i = 0; i < width + 2; ++i) {
            if (output[i] != (i >= 1 && i <= count ? 0x1234'5678U : 0xDEAD'BEEFU)) {
                return 2;
            }
        }
    }
    return 0;
}
