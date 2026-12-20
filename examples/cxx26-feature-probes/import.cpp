import std;

int main()
{
    std::vector values {5, 3, 1, 4, 2};
    std::ranges::sort(values);
    std::println("{}", values);
    return values == std::vector{1, 2, 3, 4, 5} ? 0 : 1;
}
