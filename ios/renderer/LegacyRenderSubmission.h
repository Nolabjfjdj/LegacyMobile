#pragma once

#include "LegacyVertexBatch.h"

namespace ios_renderer {

enum class LegacyRenderVertexType : int {
    Standard = 0,
    Compressed = 1,
    StandardLit = 2,
    StandardTexgen = 3,
    Count = 4
};

bool prepareLegacyRenderSubmission(
    const void* source,
    std::size_t vertexCount,
    int renderPrimitiveType,
    int renderVertexType,
    PreparedVertexBatch& destination);

}
