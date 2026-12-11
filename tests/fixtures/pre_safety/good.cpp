int main()
{
    const int value{42};
    const int* pointer{&value};
    return *pointer == 42 ? 0 : 1;
}
