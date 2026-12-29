# Type Selection And Numeric Safety

Canonical authority: FEAT-034, FEAT-035, FEAT-036, FEAT-037, FEAT-038,
FEAT-039; also SAFE-003, SAFE-017, FEAT-001, FEAT-003 and PERF-003.
Read DATA_MODELING.md, SAFETY_AND_LIFETIME.md and applicable performance guides.

## Selection contract

Establish units, legal range (including intermediates), precision/error budget,
representation constraints, overflow and conversion behavior, target ABI and
resource budget before choosing a type. Distinguish storage, computation,
accumulation and boundary types. Prefer simple defaults unless requirements
justify alternatives; never mechanically migrate existing interfaces.
Use a strong domain value rather than an alias alone to prevent mixing IDs,
units, quantities or currencies. Use `bool` for two-state predicates, scoped
`enum class` for distinct finite states, and optional/expected when absence or
failure is part of the contract. Do not encode these as magic numeric values.

## Integer decision matrix

| Type | Choose when | Avoid / verify |
| --- | --- | --- |
| `int`, `unsigned int`, `long`, `long long`, `short` | Ordinary arithmetic with proven range; required native API types | Widths vary by ABI; unsigned only for specified modulo/bitmask or external contracts, not as validation |
| `std::int8_t`, `int16_t`, `int32_t`, `int64_t` and `uint*_t` | Exact-width storage, protocol or defined numeric range | Optional; integer promotions; aliases are not distinct domain types |
| `std::int_leastN_t`, `uint_leastN_t` | Minimum required range with smallest available width | Not an exact wire width |
| `std::int_fastN_t`, `uint_fastN_t` | Minimum required range with implementation-selected fast type | May be wider than expected; measure latency and memory bandwidth |
| `std::intmax_t`, `uintmax_t` | Interface explicitly requires maximum-width integer family | Not arbitrary precision; do not assume it covers every vendor extended integer |
| `std::size_t` | Object sizes and size-oriented APIs | Unsigned underflow, multiplication and signed conversions; use container's own `size_type` where relevant |
| `std::ptrdiff_t`, iterator `difference_type` | Valid same-array pointer differences or iterator distances | Representability and valid iterator relationship; not every size fits |
| `std::ssize(range)` (C++20) | A signed size value when an algorithm genuinely benefits from signed indexing | Converts the reported size; it does not validate representability and is not a container size or iterator difference type |
| `std::intptr_t`, `uintptr_t` | Necessary low-level pointer/integer interoperation | Optional through C++26; never pointer persistence, ownership or permission to dereference |

Keep size/capacity and iterator distance distinct: use a container's `size_type`
(or `std::size_t` for size-oriented APIs) for sizes and capacities, and its
iterator `difference_type` for iterator distances. Use C++20 `std::ssize(range)`
only when the algorithm benefits from signed indexing. For a container, its
result type is `std::common_type_t<std::ptrdiff_t,
std::make_signed_t<decltype(range.size())>>`; the built-in array overload returns
`std::ptrdiff_t`. `std::ssize` converts the reported size but does not verify
that it is representable in the result type. Establish that bound before relying
on the result, and prove non-negativity and range before converting a signed
index back to the container's `size_type`.

Use `std::numeric_limits<T>::digits`, `lowest()`, `max()` and other applicable
properties; use `sizeof(T) * CHAR_BIT` for storage bits, not value bits.
For SYN-004 and SYN-017 see [source layout](SOURCE_LAYOUT.md). Document
the owning namespace, signedness, range and platform prerequisites of any
primitive alias. An alias cannot provide unit safety or define wire order.
For internal enums the default scoped base is usually sufficient. For a
specified two-octet field, verify octet size and exact-width availability,
decode byte order, then check membership. Preserve existing ABI choices.

Check `INTN_MAX`/`UINTN_MAX` or a compile probe before optional exact-width aliases.
Do not invent `std::int128_t`, `std::uint128_t`, 256-bit aliases or standardized
`_BitInt` in C++ merely because the compiler or C language supports them.
Vendor `__int128`, `_BitInt` or multiprecision facilities require a documented
boundary, exact compiler probe and fallback/error strategy. Use arbitrary
precision only for an actual range requirement. C++26 width macros include
`INTN_WIDTH`, `UINTN_WIDTH`, `INT_FASTN_WIDTH`, `INT_LEASTN_WIDTH` and matching
unsigned/max/pointer families; probe them individually and do not require them
in older modes. Prefer typed limits over macro arithmetic where possible.
C++29 working draft adoption of P3248R5 requires pointer-capable aliases; this
is not a guarantee for current C++23/26 builds. P4378R0 proposes further C23
alignment; do not treat the proposal as an adopted exact-width guarantee.

## Floating-point decision matrix

`float`, `double`, `long double` are fundamental types; their exact format is
implementation-dependent. Default to `double` for ordinary real-valued
computation when the range and error contract fit; use `float` for justified
memory/bandwidth, graphics or native compute interfaces; use `long double`
only when actual extra precision/range or an API contract justifies it.

C++23 `<stdfloat>` provides optional aliases to extended types, not aliases to
`float`, `double` or `long double`. Check actual overload resolution, ABI,
formatting, math, conversion, `numeric_limits`, SIMD and library integration.

| Extended type | Format | Significand bits | Typical role / tradeoff |
| --- | --- | ---: | --- |
| `std::float16_t` | binary16 | 11 | Compact graphics/ML/storage; limited exponent range, accumulate wider |
| `std::bfloat16_t` | bfloat16 | 8 | ML range similar to binary32; low significand precision, accumulate wider |
| `std::float32_t` | binary32 | 24 | Explicit binary32 representation; not automatically interchangeable with `float` |
| `std::float64_t` | binary64 | 53 | Explicit binary64 representation; not automatically interchangeable with `double` |
| `std::float128_t` | binary128 | 113 | High-precision numerical work; verify software/hardware cost and library availability |

Probe `<stdfloat>` availability and each corresponding predefined macro:
`__STDCPP_FLOAT16_T__`, `__STDCPP_BFLOAT16_T__`, `__STDCPP_FLOAT32_T__`,
`__STDCPP_FLOAT64_T__`, `__STDCPP_FLOAT128_T__`. Probe the actual required
operations, not only header presence. C++23 literals use `f16`, `bf16`, `f32`,
`f64`, `f128` (or uppercase forms), only when supported. Never silently
substitute a type with different range, rounding, accuracy, format or ABI.

```cpp
#if __has_include(<stdfloat>)
#include <stdfloat>

#if defined(__STDCPP_FLOAT16_T__) && __STDCPP_FLOAT16_T__ == 1
using StorageReal = std::float16_t;
#endif
#endif
```

The conditional alias illustrates a native capability gate, not a complete
fallback. Required unsupported features must fail configuration explicitly;
optional features need a separately tested fallback with its own contract.
Probe compile/link/runtime behavior as appropriate, and report selected path.

## Arithmetic and conversion rules

- Check operands and intermediates before arithmetic; widening the result
  after multiplication is too late. Validate subtraction and division,
  including signed minimum divided by -1, shift counts and promoted operands.
- Unsigned arithmetic is modulo its range; signed overflow is UB. Integral
  promotions can make small unsigned operands compute in signed `int`.
  Use modulo only when the domain explicitly calls for it.
- Use C++20 `std::cmp_*` and `std::in_range<T>` for supported integer types;
  they are not general floating-point, enumeration or character conversions.
  Explicit casts do not constitute validation. Never assume `std::clamp`
  can repair overflow that already occurred.
- C++26 draft checked arithmetic in `<stdckdint.h>` (`ckd_add`, `ckd_sub`,
  `ckd_mul`) reports overflow; consume the result only according to its contract.
  Probe `__cpp_lib_stdckdint_h` and exact call expressions.
- C++26 draft `<numeric>` saturation APIs use `std::saturating_add`,
  `saturating_sub`, `saturating_mul`, `saturating_div`, `saturating_cast`
  after P4052R0. Earlier implementations may expose old `add_sat`-style
  names. Probe actual spelling as well as `__cpp_lib_saturation_arithmetic`;
  division by zero remains invalid. Saturation is not a general error policy.
- Floating-to-integer conversion must establish finiteness and representability
  of the truncated value before conversion; do not blindly compare to a rounded
  floating-point version of the integer maximum. Define truncation/rounding.
- Integer-to-floating and floating-to-floating conversions can lose precision
  or range. Specify error budgets, absolute/relative tolerances where suitable,
  and explicit NaN/infinity/signed-zero policies. Use `lowest()` for most-negative
  finite value, not floating-point `min()` (smallest positive normal).
- Avoid blanket epsilon comparisons: exact comparison is valid where the
  contract requires it; approximate comparisons require scale and domain.
  Do not use naive floating ordering with NaNs as a strict weak ordering.
- For exact money/accounting/decimal quantities choose bounded checked minor
  units or a verified decimal/fixed-point/multiprecision representation with
  explicit scale, rounding, currency, intermediate range and overflow policy.
  No binary floating substitution merely for convenience.

```cpp
#include <cstdint>
#include <optional>
#include <utility>

[[nodiscard]] constexpr std::optional<std::uint16_t> toWireCount(int value) noexcept
{
    if (!std::in_range<std::uint16_t>(value)) {
        return std::nullopt;
    }
    return static_cast<std::uint16_t>(value);
}
```

The example assumes an available exact 16-bit unsigned type; a protocol that
requires it must explicitly reject unsupported targets. Negative counts and
out-of-range counts produce failure, not clamping or wraparound.

## Other basic types and RTTI

Use `std::byte` for opaque byte storage, bit operations and byte views;
use unsigned integer types for arithmetic; use character types for text and
explicit encodings (`char8_t`, `char16_t`, `char32_t`; `wchar_t` is platform
specific). Plain `char` signedness varies; `uint8_t` may alias unsigned char
and select character overloads in I/O. A C++ byte need not be eight bits.
Use `nullptr` for null and `std::nullptr_t` only for relevant overload/type
contracts. `std::max_align_t` does not cover every over-aligned user type;
use `alignof`, `alignas` and matched allocation/deallocation as required.
Use `offsetof` portably for standard-layout types and obey layout constraints.
`std::type_info`/`std::type_index` are runtime type identity tools, not stable
wire IDs; `name()` and hash values are not portable persistence formats.
Use RTTI where runtime polymorphism requires it, not as a replacement for
static constraints. Probe RTTI configuration, handle failed `dynamic_cast`
(pointer null or reference `std::bad_cast`), and account for `std::bad_typeid`
when applying typeid to an invalid null polymorphic indirection.

## Boundaries and performance evidence

Exact-width numeric types do not guarantee struct layout, byte order, padding,
alignment, stable ABI or safe type-punning. Encode/decode fields explicitly,
check bounds and endianness, validate bit representations; use `std::bit_cast`
only when its type/size and representation preconditions are met. Never serialize
pointer values, native `size_t`, raw padded objects or RTTI names as portable IDs.
Preserve C/Qt/OS ABI types at adapter boundaries and validate conversions.

For compact arrays, bandwidth-sensitive paths, SIMD, graphics or ML, compare
storage width, alignment, vector lanes, conversion overhead, instruction
support, register pressure, accumulator width, error and end-to-end throughput.
Do not assume float16/bfloat16/fast integer aliases are faster, or float128
is hardware accelerated. Avoid fast-math when NaN, signed zero, rounding or
reproducibility are contractual. Measure representative optimized workloads
against equivalent accuracy/semantics; keep baseline and target metadata.

Verify limits, just-outside bounds, mixed signedness, intermediate overflow,
zero divisors, shift edge cases, rounding boundaries, NaN/Inf/subnormals and
serialization round trips as applicable. Record native/fallback/unsupported
status per compiler + standard library + target + language mode. Run available
conversion warnings, UB sanitizers and relevant tests; do not claim proof or
cross-platform results without evidence.

## References (reviewed 2026-12-14)

- [Type support](https://en.cppreference.com/cpp/types)
- [Integer types](https://en.cppreference.com/cpp/types/integer)
- [`std::size` and `std::ssize`](https://en.cppreference.com/w/cpp/iterator/size)
- [Extended floating-point types](https://en.cppreference.com/cpp/types/floating-point)
- [P1467R9](https://wg21.link/p1467r9), extended floating-point types
- [P3248R5](https://wg21.link/p3248r5), C++29 draft pointer-capable integers
- [P4378R0](https://wg21.link/p4378r0), C23 exact-width alignment proposal
- [P4052R0](https://wg21.link/p4052r0), saturation API renaming
- [Checked integer arithmetic](https://en.cppreference.com/cpp/header/stdckdint.h)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines), ES.100–ES.107 and applicable type/conversion rules
