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

static_assert(sizeof(float) == 4, "Metal vertex data requires 32-bit floats");
static_assert(sizeof(LegacyVertex) == 48, "Unexpected Metal vertex stride");
static_assert(offsetof(LegacyVertex, position) == 0, "Unexpected position offset");
static_assert(offsetof(LegacyVertex, uv) == 12, "Unexpected UV offset");
static_assert(offsetof(LegacyVertex, color) == 20, "Unexpected color offset");
static_assert(offsetof(LegacyVertex, normal) == 36, "Unexpected normal offset");

bool decodeLegacyStandardVertices(const void* source, std::size_t vertexCount,
                                  std::vector<LegacyVertex>& destination);

}
