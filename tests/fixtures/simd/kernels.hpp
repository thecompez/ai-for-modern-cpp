#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace simd_reference {

using Element = std::uint32_t;

/**
 * @brief Add equal-length spans with unsigned modulo-2^32 semantics.
 * @pre Live storage; destination is disjoint from each input or exactly
 * aliases it. Partial destination overlap is excluded.
 * @note No over-alignment is assumed. All three kernels share this contract.
 */
void scalarAdd(std::span<Element> dst, std::span<const Element> a, std::span<const Element> b);

void autoAdd(std::span<Element> dst, std::span<const Element> a, std::span<const Element> b);

void vectorAdd(std::span<Element> dst, std::span<const Element> a, std::span<const Element> b);

[[nodiscard]] auto vectorWidth() noexcept -> std::size_t;

[[nodiscard]] auto backend() noexcept -> const char*;

}
