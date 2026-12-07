#pragma once

#include "LegacyVertexDecoder.h"
#include <cstddef>
#include <vector>

namespace ios_renderer {

enum class LegacyPrimitive {
    TriangleList,
    TriangleStrip,
    TriangleFan,
    QuadList,
    LineList,
    LineStrip
};

struct PreparedVertexBatch {
    LegacyPrimitive primitive;
    std::vector<LegacyVertex> vertices;
};

bool prepareLegacyVertexBatch(const void* source, std::size_t vertexCount,
                              LegacyPrimitive primitive,
                              PreparedVertexBatch& destination);

}
