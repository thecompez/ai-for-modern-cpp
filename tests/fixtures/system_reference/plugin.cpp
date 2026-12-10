#include "plugin_api.h"

#include <limits>
#include <new>

namespace {

struct State final {
    int32_t calls{};
};

extern "C" void* create()
{
    return new (std::nothrow) State{};
}

extern "C" int32_t process(void* handle, int32_t input, int32_t* output)
{
    if (!handle || !output || input < 0 || input > std::numeric_limits<int32_t>::max() / 2) {
        return 1;
    }
    auto& state = *static_cast<State*>(handle);
    if (state.calls == std::numeric_limits<int32_t>::max()) {
        return 2;
    }
    ++state.calls;
    *output = input * 2;
    return 0;
}

extern "C" void destroy(void* handle)
{
    delete static_cast<State*>(handle);
}

const ReferencePluginApi api{
    .version = 1,
    .size = sizeof(ReferencePluginApi),
    .create = create,
    .process = process,
    .destroy = destroy,
};

}

extern "C" REFERENCE_EXPORT const ReferencePluginApi* reference_get_api(uint32_t requested_version)
{
    return requested_version == api.version ? &api : nullptr;
}
