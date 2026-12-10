export module example.domain;

export namespace example {

struct Quantity final {
    int value{};
};

[[nodiscard]] constexpr bool valid(Quantity quantity) noexcept
{
    return quantity.value > 0;
}

}
