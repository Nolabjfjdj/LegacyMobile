#pragma once

#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

bool LegacyMobileSubmitRenderBatch(
    const void* vertices,
    std::size_t vertexCount,
    int primitiveType,
    int vertexType);

#ifdef __cplusplus
}
#endif
