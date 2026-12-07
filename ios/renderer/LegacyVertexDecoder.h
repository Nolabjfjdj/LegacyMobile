#pragma once

#include <cstddef>
#include <vector>

namespace ios_renderer {

struct LegacyVertex {
    float position[3];
    float uv[2];
    float color[4];
    float normal[3];
};

bool decodeLegacyStandardVertices(const void* source, std::size_t vertexCount,
                                  std::vector<LegacyVertex>& destination);

}
