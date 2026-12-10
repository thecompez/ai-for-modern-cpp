#pragma once

#include <stdint.h>

#if defined(_WIN32)
#if defined(REFERENCE_PLUGIN_BUILD)
#define REFERENCE_EXPORT __declspec(dllexport)
#else
#define REFERENCE_EXPORT
#endif
#else
#define REFERENCE_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ReferencePluginApi {
    uint32_t version;
    uint32_t size;
    void* (*create)(void);
    int32_t (*process)(void* handle, int32_t input, int32_t* output);
    void (*destroy)(void* handle);
} ReferencePluginApi;

typedef const ReferencePluginApi* (*ReferenceGetApi)(uint32_t requested_version);

REFERENCE_EXPORT const ReferencePluginApi* reference_get_api(uint32_t requested_version);

#ifdef __cplusplus
}
#endif
