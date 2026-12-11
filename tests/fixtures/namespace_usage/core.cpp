module example.namespace_usage;

namespace namespace_example::core {

auto Account::balance() const noexcept -> Quantity
{
    return {.value = 42};
}

}
