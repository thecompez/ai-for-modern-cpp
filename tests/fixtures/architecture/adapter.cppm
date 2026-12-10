export module example.adapter;

import example.application;
import example.domain;

export namespace example {

class MemoryStore final {
public:
    [[nodiscard]] bool save(Quantity quantity) noexcept
    {
        m_value = quantity.value;
        return true;
    }

    [[nodiscard]] int value() const noexcept
    {
        return m_value;
    }

private:
    int m_value{};
};

static_assert(QuantityStore<MemoryStore>);

}
