#include "QuadTriangulation.h"

#include <limits>

namespace ios_renderer {

bool expandQuadListToTriangles(const std::vector<LegacyVertex>& quads,
                               std::vector<LegacyVertex>& triangles) {
    triangles.clear();
    if (quads.size() % 4 != 0) return false;
    if (quads.size() > std::numeric_limits<std::size_t>::max() / 6 * 4) {
        return false;
    }

    triangles.reserve((quads.size() / 4) * 6);
    for (std::size_t index = 0; index < quads.size(); index += 4) {
        triangles.push_back(quads[index]);
        triangles.push_back(quads[index + 1]);
        triangles.push_back(quads[index + 2]);
        triangles.push_back(quads[index]);
        triangles.push_back(quads[index + 2]);
        triangles.push_back(quads[index + 3]);
    }
    return true;
}

bool expandTriangleFanToList(const std::vector<LegacyVertex>& fan,
                             std::vector<LegacyVertex>& triangles) {
    triangles.clear();
    if (fan.size() < 3) return false;
    if (fan.size() - 2 >
        std::numeric_limits<std::size_t>::max() / 3) {
        return false;
    }

    triangles.reserve((fan.size() - 2) * 3);
    for (std::size_t index = 1; index + 1 < fan.size(); ++index) {
        triangles.push_back(fan[0]);
        triangles.push_back(fan[index]);
        triangles.push_back(fan[index + 1]);
    }
    return true;
}

}
