#include "../QuadTriangulation.h"

#include <cassert>
#include <vector>

using ios_renderer::LegacyVertex;
using ios_renderer::expandQuadListToTriangles;

namespace {

LegacyVertex vertex(float x) {
    LegacyVertex result{};
    result.position[0] = x;
    return result;
}

void testQuadOrder() {
    std::vector<LegacyVertex> quads{
        vertex(0.0f), vertex(1.0f), vertex(2.0f), vertex(3.0f)
    };
    std::vector<LegacyVertex> triangles;
    assert(expandQuadListToTriangles(quads, triangles));
    assert(triangles.size() == 6);
    const float expected[] = {0.0f, 1.0f, 2.0f, 0.0f, 2.0f, 3.0f};
    for (std::size_t i = 0; i < triangles.size(); ++i) {
        assert(triangles[i].position[0] == expected[i]);
    }
}

void testEmptyAndInvalidCounts() {
    std::vector<LegacyVertex> triangles(1);
    assert(expandQuadListToTriangles({}, triangles));
    assert(triangles.empty());

    std::vector<LegacyVertex> incomplete{vertex(0.0f)};
    assert(!expandQuadListToTriangles(incomplete, triangles));
    assert(triangles.empty());
}

}

int main() {
    testQuadOrder();
    testEmptyAndInvalidCounts();
    return 0;
}
