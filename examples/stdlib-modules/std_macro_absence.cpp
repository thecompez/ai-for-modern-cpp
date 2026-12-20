import std;

#ifdef assert
#error A named standard library module must not import the assert macro.
#endif

int main()
{
    return std::string_view{"native"}.size() == 6 ? 0 : 1;
}
