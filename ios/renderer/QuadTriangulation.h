#pragma once

#include <vector>

#include "LegacyVertexDecoder.h"

namespace ios_renderer {

bool expandQuadListToTriangles(const std::vector<LegacyVertex>& quads,
                               std::vector<LegacyVertex>& triangles);
bool expandTriangleFanToList(const std::vector<LegacyVertex>& fan,
                             std::vector<LegacyVertex>& triangles);

}
