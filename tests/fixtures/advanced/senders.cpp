#include <execution>
#include <tuple>

#if !defined(__cpp_lib_senders) || __cpp_lib_senders < 202406L
#error "Standard senders not advertised"
#endif

auto main() -> int
{
    const auto value = std::this_thread::sync_wait(std::execution::just(42));
    return value && std::get<0>(*value) == 42 ? 0 : 1;
}
