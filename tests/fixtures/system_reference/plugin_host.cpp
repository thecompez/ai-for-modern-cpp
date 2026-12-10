#include "plugin_api.h"

#if defined(_WIN32)
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#include <memory>

namespace {

class Library final {
public:
    explicit Library(const char* path)
#if defined(_WIN32)
        : m_handle{LoadLibraryA(path)}
#else
        : m_handle{dlopen(path, RTLD_NOW | RTLD_LOCAL)}
#endif
    {
    }

    ~Library()
    {
        if (m_handle) {
#if defined(_WIN32)
            FreeLibrary(m_handle);
#else
            dlclose(m_handle);
#endif
        }
    }

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    [[nodiscard]] ReferenceGetApi entry() const noexcept
    {
        if (!m_handle) {
            return nullptr;
        }
#if defined(_WIN32)
        return reinterpret_cast<ReferenceGetApi>(GetProcAddress(m_handle, "reference_get_api"));
#else
        // POSIX explicitly supports converting dlsym's result to a function pointer.
        return reinterpret_cast<ReferenceGetApi>(dlsym(m_handle, "reference_get_api"));
#endif
    }

private:
#if defined(_WIN32)
    HMODULE m_handle{};
#else
    void* m_handle{};
#endif
};

[[nodiscard]] bool verify(const char* path)
{
    Library library{path};
    const auto entry = library.entry();
    if (!entry || entry(2) != nullptr) {
        return false;
    }
    const auto* api = entry(1);
    if (!api || api->version != 1 || api->size < sizeof(ReferencePluginApi) || !api->create ||
        !api->process || !api->destroy) {
        return false;
    }
    // The instance is destroyed before library leaves scope; no plugin pointers escape.
    const std::unique_ptr<void, decltype(api->destroy)> instance{api->create(), api->destroy};
    if (!instance) {
        return false;
    }
    int32_t output = 17;
    if (api->process(instance.get(), -1, &output) == 0 || output != 17 ||
        api->process(nullptr, 3, &output) == 0 || output != 17 ||
        api->process(instance.get(), 3, nullptr) == 0) {
        return false;
    }
    return api->process(instance.get(), 21, &output) == 0 && output == 42;
}

}

int main(int argc, char** argv)
{
    if (argc != 2) {
        return 2;
    }
    return verify(argv[1]) && verify(argv[1]) ? 0 : 1;
}
