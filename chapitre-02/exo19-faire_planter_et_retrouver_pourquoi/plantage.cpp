int main()
{
    volatile int *pointeurNul = nullptr;
    *pointeurNul = 42;

    return 0;
}
