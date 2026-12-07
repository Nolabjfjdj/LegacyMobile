#include "LegacyVertexBatch.h"

#include "QuadTriangulation.h"

namespace ios_renderer {

bool prepareLegacyVertexBatch(const void* source, std::size_t vertexCount,
                              LegacyPrimitive primitive,
                              PreparedVertexBatch& destination) {
    destination.vertices.clear();
    destination.primitive = primitive;

    if (primitive == LegacyPrimitive::QuadList) {
        destination.primitive = LegacyPrimitive::TriangleList;
    }

    if (vertexCount == 0) {
        return true;
    }

    std::vector<LegacyVertex> decoded;
    if (!decodeLegacyStandardVertices(source, vertexCount, decoded)) {
        return false;
    }

    if (primitive == LegacyPrimitive::QuadList) {
        if (!expandQuadListToTriangles(decoded, destination.vertices)) {
            return false;
        }
        return true;
    }

    switch (primitive) {
        case LegacyPrimitive::TriangleList:
            if (vertexCount % 3 != 0) return false;
            break;
        case LegacyPrimitive::TriangleStrip:
        case LegacyPrimitive::TriangleFan:
            if (vertexCount < 3) return false;
            break;
        case LegacyPrimitive::LineList:
            if (vertexCount % 2 != 0) return false;
            break;
        case LegacyPrimitive::LineStrip:
            if (vertexCount < 2) return false;
            break;
        case LegacyPrimitive::QuadList:
            return false;
        default:
            return false;
    }

    destination.vertices.swap(decoded);
    return true;
}

}
