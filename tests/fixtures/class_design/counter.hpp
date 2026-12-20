#ifndef AIMCPP_CLASS_DESIGN_COUNTER_HPP
#define AIMCPP_CLASS_DESIGN_COUNTER_HPP

#include <memory>

namespace class_design {

/*! @brief A noncopyable counter whose implementation is hidden from consumers. */
class Counter final
{
public:
    /*! @brief Create a counter with an initial value of zero. */
    Counter();

    /*! @brief Destroy the complete implementation. */
    ~Counter();

    Counter(const Counter&) = delete;
    Counter& operator=(const Counter&) = delete;

    /*! @brief Increase the counter by one. */
    void increment() noexcept;

    /*! @brief Read the current value; this fixture is thread-confined. */
    [[nodiscard]] unsigned value() const noexcept;

private:
    struct Impl;

    std::unique_ptr<Impl> m_impl;
};

}

#endif
