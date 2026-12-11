export module example.namespace_usage;

export namespace namespace_example::core {

struct Quantity final {
    int value{};
};

[[nodiscard]] constexpr int read(Quantity quantity) noexcept
{
    return quantity.value;
}

[[nodiscard]] constexpr int select(int value) noexcept
{
    return value;
}

struct Account final {
    [[nodiscard]] auto balance() const noexcept -> Quantity;
};

}
