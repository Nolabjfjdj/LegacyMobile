#include "LegacyRenderSubmission.h"

namespace ios_renderer {

bool prepareLegacyRenderSubmission(
    const void* source,
    std::size_t vertexCount,
    int renderPrimitiveType,
    int renderVertexType,
    PreparedVertexBatch& destination) {
    destination = {};

    if (renderVertexType !=
        static_cast<int>(LegacyRenderVertexType::Standard)) {
        return false;
    }

    LegacyPrimitive primitive;
    switch (renderPrimitiveType) {
        case 0:
            primitive = LegacyPrimitive::TriangleList;
            break;
        case 1:
            primitive = LegacyPrimitive::TriangleStrip;
            break;
        case 2:
            primitive = LegacyPrimitive::TriangleFan;
            break;
        case 3:
            primitive = LegacyPrimitive::QuadList;
            break;
        case 4:
            primitive = LegacyPrimitive::LineList;
            break;
        case 5:
            primitive = LegacyPrimitive::LineStrip;
            break;
        default:
            return false;
    }

    return prepareLegacyVertexBatch(
        source, vertexCount, primitive, destination);
}

}
