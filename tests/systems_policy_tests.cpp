#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>

namespace {

enum class Status { Idle, Running, Stopped };

// clang-format off: preserve Allman layout and per-group opcode columns.
/*! @brief Wire values. Gaps are reserved. */
enum class Opcode : std::uint16_t
{
    Connect    = 0x0001,
    Disconnect = 0x0002,

    Read  = 0x0010,
    Write = 0x0011,

    Authenticate = 0x0020,
    Revoke       = 0x0021,
};
// clang-format on

[[nodiscard]] constexpr auto decodeOpcode(std::uint32_t wire) noexcept -> std::optional<Opcode>
{
    if (!std::in_range<std::uint16_t>(wire)) return std::nullopt;
    switch (static_cast<Opcode>(wire)) {
    case Opcode::Connect:
    case Opcode::Disconnect:
    case Opcode::Read:
    case Opcode::Write:
    case Opcode::Authenticate:
    case Opcode::Revoke:
        return static_cast<Opcode>(wire);
    }
    return std::nullopt;
}

// clang-format off: preserve flag columns and Allman layout.
enum class Permission : std::uint8_t
{
    None    = 0,
    Read    = 1U << 0,
    Write   = 1U << 1,
    Execute = 1U << 2,
    All     = Read | Write | Execute,
};
// clang-format on

[[nodiscard]] constexpr Permission operator|(Permission left, Permission right) noexcept
{
    return static_cast<Permission>(std::to_underlying(left) | std::to_underlying(right));
}

[[nodiscard]] constexpr auto decodePermissions(std::uint32_t bits) noexcept -> std::optional<Permission>
{
    constexpr auto allowed = std::uint32_t{std::to_underlying(Permission::All)};
    if ((bits & ~allowed) != 0) return std::nullopt;
    return static_cast<Permission>(bits);
}

static_assert(std::popcount(std::to_underlying(Permission::All)) == 3);
static_assert(decodePermissions(0x03) == (Permission::Read | Permission::Write));
static_assert(!decodePermissions(0x08));
static_assert(!decodePermissions(0x0101));
static_assert(decodeOpcode(0x0021) == Opcode::Revoke);
static_assert(!decodeOpcode(0x0003));
static_assert(!decodeOpcode(0x0001'0001));

// clang-format off: preserve related dimensions.
constexpr std::size_t capacity  = 65'536;
constexpr std::size_t pageSize  = 4096;
constexpr std::size_t blockSize = 256;
// clang-format on

static_assert(std::has_single_bit(pageSize));
static_assert(blockSize > 0 && blockSize <= pageSize);
static_assert(pageSize % blockSize == 0);
static_assert(capacity % pageSize == 0);

constexpr auto pageCount = capacity / pageSize;

static_assert(pageCount * pageSize == capacity);

// clang-format off: preserve octet rows in transmission order.
constexpr auto signature = std::to_array<std::uint8_t>(
{
    0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6, 0x07, 0x18,
    0x29, 0x3A, 0x4B, 0x5C, 0x6D, 0x7E, 0x8F, 0x90,
});
// clang-format on

static_assert(signature.size() == 16);
static_assert(signature.front() == 0xA1 && signature.back() == 0x90);

}

int main()
{
    for (std::uint32_t raw = 0; raw <= std::numeric_limits<std::uint16_t>::max(); ++raw) {
        const bool known = raw == 0x0001 || raw == 0x0002 || raw == 0x0010 || raw == 0x0011 || raw == 0x0020 || raw == 0x0021;
        const auto opcode = decodeOpcode(raw);
        if (known != opcode.has_value() || (opcode && std::to_underlying(*opcode) != raw)) return 1;
        if (decodePermissions(raw).has_value() != (raw <= 0x07)) return 2;
    }
    return 0;
}
