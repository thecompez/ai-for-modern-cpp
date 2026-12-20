import std.compat;

int main()
{
    constexpr char text[] = "native";
    return ::strlen(text) == std::strlen(text) && ::strlen(text) == 6 ? 0 : 1;
}
