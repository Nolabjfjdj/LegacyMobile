#include "../LegacyGLPrimitive.h"

#include <cassert>

using ios_renderer::LegacyPrimitive;

int main() {
    LegacyPrimitive primitive = LegacyPrimitive::TriangleList;

    assert(ios_renderer::mapLegacyGLPrimitive(0x0001, primitive));
    assert(primitive == LegacyPrimitive::LineList);
    assert(ios_renderer::mapLegacyGLPrimitive(0x0003, primitive));
    assert(primitive == LegacyPrimitive::LineStrip);
    assert(ios_renderer::mapLegacyGLPrimitive(0x0004, primitive));
    assert(primitive == LegacyPrimitive::TriangleList);
    assert(ios_renderer::mapLegacyGLPrimitive(0x0005, primitive));
    assert(primitive == LegacyPrimitive::TriangleStrip);
    assert(ios_renderer::mapLegacyGLPrimitive(0x0006, primitive));
    assert(primitive == LegacyPrimitive::TriangleFan);
    assert(ios_renderer::mapLegacyGLPrimitive(0x0007, primitive));
    assert(primitive == LegacyPrimitive::QuadList);

    assert(!ios_renderer::mapLegacyGLPrimitive(0x0000, primitive));
    assert(!ios_renderer::mapLegacyGLPrimitive(0x0002, primitive));
    assert(!ios_renderer::mapLegacyGLPrimitive(0x0008, primitive));
    return 0;
}
