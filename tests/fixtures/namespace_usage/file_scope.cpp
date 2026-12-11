import example.namespace_usage;

// Deliberate implementation-only exception: one narrow project namespace;
// the translation unit owns no unrelated overloads or public declarations.
using namespace namespace_example::core;

int main()
{
    return read(Account{}.balance()) == 42 ? 0 : 1;
}
