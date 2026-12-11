// Deliberately incorrect negative fixture; never execute.
int* dangling()
{
    int value{42};
    return &value;
}

int main()
{
    return 0;
}
