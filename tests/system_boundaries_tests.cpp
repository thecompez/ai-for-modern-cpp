#include <array>
#include <chrono>
#include <concepts>
#include <print>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <version>

#if defined(__cpp_lib_syncbuf)
#include <syncstream>
#endif

#if defined(__cpp_lib_spanstream)
#include <spanstream>
#endif

namespace {

struct UniqueResource final {
    UniqueResource() = default;
    UniqueResource(const UniqueResource&) = delete;
    UniqueResource& operator=(const UniqueResource&) = delete;
};

constexpr int setPort(int value) noexcept
{
    return value;
}

int setPort(double) = delete;

template <typename T>
concept PortArgument = requires(T value) {
    { setPort(value) } -> std::same_as<int>;
};

static_assert(!std::is_copy_constructible_v<UniqueResource>);
static_assert(!std::is_move_constructible_v<UniqueResource>);
static_assert(!std::is_copy_assignable_v<UniqueResource>);
static_assert(PortArgument<int>);
static_assert(!PortArgument<double>);
static_assert(setPort(80) == 80);

using std::chrono::days;

using std::chrono::December;

using std::chrono::February;

using std::chrono::milliseconds;

using std::chrono::seconds;

using std::chrono::sys_days;

using std::chrono::year;

constexpr auto leapDate = year{2024} / February / 29;

constexpr auto invalidDate = year{2026} / February / 29;

constexpr auto date = year{2026} / December / 10;

static_assert(leapDate.ok());
static_assert(!invalidDate.ok());
static_assert(date.ok());
static_assert(sys_days{date} + days{1} == sys_days{year{2026} / December / 11});
static_assert(milliseconds{2500} == seconds{2} + milliseconds{500});
static_assert(std::chrono::floor<seconds>(milliseconds{-1500}) == seconds{-2});
static_assert(std::chrono::steady_clock::is_steady);

constexpr std::string_view bytes{"a\0b", 3};

constexpr std::string_view pattern = R"rx(\d{2}-\d{2})rx";

constexpr std::u8string_view utf8 = u8"\u00E9";

static_assert(bytes.size() == 3 && bytes[1] == '\0');
static_assert(std::string_view{"a\0b"}.size() == 1);
static_assert(pattern.starts_with(R"(\d)"));
static_assert(utf8.size() == 2);
static_assert(std::same_as<decltype(u8"text"[0]), const char8_t&>);

#if defined(__cpp_lib_syncbuf)
bool synchronizedStream()
{
    std::ostringstream sink;
    {
        std::osyncstream record{sink};
        record << "first:" << 42;
    }
    {
        std::osyncstream record{sink};
        record << ";second";
    }
    return sink.str() == "first:42;second";
}
#endif

#if defined(__cpp_lib_spanstream)
bool boundedStream()
{
    std::array<char, 4> storage{};
    std::ospanstream output{std::span<char>{storage}};
    output << "abc";
    if (!output || std::string_view{output.span().data(), output.span().size()} != "abc") {
        return false;
    }
    output << "too-long";
    return output.fail();
}
#endif

} // namespace

int main()
{
#if defined(__cpp_lib_syncbuf)
    if (!synchronizedStream()) {
        return 1;
    }
    std::println("osyncstream: verified");
#else
    std::println("osyncstream: NOT VERIFIED (library feature unavailable)");
#endif
#if defined(__cpp_lib_spanstream)
    if (!boundedStream()) {
        return 2;
    }
    std::println("spanstream: verified");
#else
    std::println("spanstream: NOT VERIFIED (library feature unavailable)");
#endif
    return 0;
}
