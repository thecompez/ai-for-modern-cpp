// Deliberately incorrect negative fixture; never execute.
int main()
{
    int* pointer{nullptr};
    {
        int value{42};
        pointer = &value;
    }
    return *pointer;
}
