import example.namespace_usage;

namespace namespace_example::other {

struct Argument final {};

[[nodiscard]] constexpr int select(Argument) noexcept
{
    return 2;
}

}

namespace namespace_example::adapter {

[[nodiscard]] constexpr int select(...) noexcept
{
    return 1;
}

}

namespace {

namespace core = namespace_example::core;

[[nodiscard]] constexpr bool verifyLocalDirective()
{
    using namespace namespace_example::core;

    return read(Quantity{42}) == 42;
}

[[nodiscard]] constexpr bool verifySelectiveDeclaration()
{
    using namespace_example::core::Quantity;
    using namespace_example::core::read;

    return read(Quantity{42}) == core::read(core::Quantity{42});
}

[[nodiscard]] constexpr bool verifyAdl()
{
    using namespace_example::adapter::select;

    const namespace_example::other::Argument argument;
    // Unqualified lookup adds the associated namespace's exact match.
    return select(argument) == 2 && namespace_example::adapter::select(argument) == 1;
}

static_assert(verifyLocalDirective());
static_assert(verifySelectiveDeclaration());
static_assert(verifyAdl());

}

// Cohesive private entry point: the directive is limited to this function.
int main()
{
    using namespace namespace_example::core;

    return read(Account{}.balance()) == 42 ? 0 : 1;
}
