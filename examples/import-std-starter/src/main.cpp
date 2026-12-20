import std;
import starter.core;

int main()
{
    auto values = starter::sortedValues({5, 3, 1, 4, 2});
    std::println("{}", values);
    return values == std::vector{1, 2, 3, 4, 5} ? 0 : 1;
}
