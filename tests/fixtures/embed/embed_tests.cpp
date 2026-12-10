#include <algorithm>
#include <array>
#include <climits>
#include <cstddef>
#include <print>
#include <span>

namespace {

static_assert(CHAR_BIT == 8, "The fixture's resource format uses octets");

constexpr unsigned char expected[]{
    0x41,
    0x49,
    0x4d,
    0x43,
    0x50,
    0x50,
    0x2d,
    0x72,
    0x65,
    0x73,
    0x6f,
    0x75,
    0x72,
    0x63,
    0x65,
    0x0a,
    0x00,
    0xff,
    0x80};

constexpr unsigned char embedded[]{
#if defined(AIMCPP_USE_EMBED)
#embed AIMCPP_EMBED_RESOURCE
#else
#include "resource.inc"
#endif
};

static_assert(std::ranges::equal(embedded, expected));

#if defined(AIMCPP_USE_EMBED)
#if !defined(__has_embed)
#error "Resource detection is required for the native reference"
#endif
#if __has_embed(AIMCPP_EMBED_RESOURCE) != __STDC_EMBED_FOUND__
#error "Nonempty resource was not found"
#endif
#if __has_embed(AIMCPP_EMBED_EMPTY) != __STDC_EMBED_EMPTY__
#error "Empty resource was not detected"
#endif
#if __has_embed(AIMCPP_EMBED_MISSING) != __STDC_EMBED_NOT_FOUND__
#error "Missing resource status is incorrect"
#endif

constexpr unsigned char decorated[]{
#embed AIMCPP_EMBED_RESOURCE limit(3) prefix(0x00, ) suffix(, 0xff)
};

constexpr unsigned char emptyAlternative[]{
#embed AIMCPP_EMBED_EMPTY prefix(0x11, ) suffix(, 0x22) if_empty(0x7f)
};

constexpr unsigned char zeroLimit[]{
#embed AIMCPP_EMBED_RESOURCE limit(0) if_empty(0x42)
};

static_assert(std::ranges::equal(decorated, std::array{0x00, 0x41, 0x49, 0x4d, 0xff}));
static_assert(std::ranges::equal(emptyAlternative, std::array{0x7f}));
static_assert(std::ranges::equal(zeroLimit, std::array{0x42}));
#endif

}

int main()
{
#if defined(AIMCPP_USE_EMBED)
#if defined(AIMCPP_EMBED_PREVIEW)
    std::println("embed backend: preview directive verified; standard macro absent");
#else
    std::println(
        "embed backend: native directive verified (resource, limit, prefix, suffix, if_empty)");
#endif
#else
    std::println(
        "embed backend: generated initializer fallback; native #embed NOT VERIFIED or disabled");
#endif
    return !std::ranges::equal(embedded, expected);
}
