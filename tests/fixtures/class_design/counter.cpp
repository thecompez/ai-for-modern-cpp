#include "counter.hpp"

namespace class_design {

struct Counter::Impl final
{
    unsigned value{};
};

Counter::Counter()
    : m_impl(std::make_unique<Impl>())
{
}

Counter::~Counter() = default;

void Counter::increment() noexcept
{
    ++m_impl->value;
}

unsigned Counter::value() const noexcept
{
    return m_impl->value;
}

}
