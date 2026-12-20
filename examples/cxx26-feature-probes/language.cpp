#if defined(_MSVC_LANG)
static_assert(_MSVC_LANG >= 202302L, "The MSVC latest mode must advertise at least C++23");
#else
static_assert(__cplusplus > 202302L, "The compiler must advertise a post-C++23 language mode");
#endif

int main()
{
    return 0;
}
