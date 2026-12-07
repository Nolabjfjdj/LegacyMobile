#include "LegacyGLPrimitive.h"

namespace ios_renderer {

bool mapLegacyGLPrimitive(int glPrimitive, LegacyPrimitive& destination) {
    switch (glPrimitive) {
        case 0x0001:
            destination = LegacyPrimitive::LineList;
            return true;
        case 0x0003:
            destination = LegacyPrimitive::LineStrip;
            return true;
        case 0x0004:
            destination = LegacyPrimitive::TriangleList;
            return true;
        case 0x0005:
            destination = LegacyPrimitive::TriangleStrip;
            return true;
        case 0x0006:
            destination = LegacyPrimitive::TriangleFan;
            return true;
        case 0x0007:
            destination = LegacyPrimitive::QuadList;
            return true;
        default:
            return false;
    }
}

}
