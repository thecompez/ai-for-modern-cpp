module;

#include <concepts>

export module example.application;

import example.domain;

export namespace example {

template <typename Store>
concept QuantityStore = requires(Store& store, Quantity quantity) {
    { store.save(quantity) } -> std::same_as<bool>;
};

template <QuantityStore Store>
[[nodiscard]] bool submit(Store& store, Quantity quantity)
{
    return valid(quantity) && store.save(quantity);
}

}
