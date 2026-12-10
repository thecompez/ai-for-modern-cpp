#include <cstdint>
#include <simd>
#include <span>

int main()
{
    using Element = std::uint32_t;
    using Vector = std::simd::vec<Element>;
    constexpr auto width = Vector::size();
    Element lhs[width]{};
    Element rhs[width]{};
    Element result[width]{};
    Element sum{};
    std::size_t count{};
    for (std::size_t i = 0; i < width; ++i) {
        lhs[i] = i % 2 == 0 ? 3U : 1U;
        rhs[i] = 2U;
        sum += lhs[i] > rhs[i] ? lhs[i] : rhs[i];
        count += lhs[i] > rhs[i];
    }

    const auto a = std::simd::unchecked_load<Vector>(std::span{lhs});
    const auto b = std::simd::unchecked_load<Vector>(std::span{rhs});
    const auto mask = a > b;
    const auto chosen = std::simd::select(mask, a, b);
    std::simd::unchecked_store(chosen, std::span{result});
    for (std::size_t i = 0; i < width; ++i) {
        if (result[i] != (lhs[i] > rhs[i] ? lhs[i] : rhs[i])) {
            return 1;
        }
    }

    return std::simd::reduce(chosen) == sum && std::simd::reduce_count(mask) == count ? 0 : 2;
}
