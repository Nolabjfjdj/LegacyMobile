#include "../LegacyMatrixAdapter.h"

#include <cassert>
#include <cmath>
#include <stdexcept>

extern "C" void LegacyMobileSubmitMatrices(const float*, const float*) {}

using ios_renderer::LegacyMatrixAdapter;

namespace {
bool near(float a, float b) { return std::fabs(a - b) < 0.0001f; }

void testLegacyMatrixCalls() {
    LegacyMatrixAdapter renderer;
    renderer.MatrixMode(0);
    renderer.MatrixSetIdentity();
    renderer.MatrixTranslate(1.0f, 2.0f, 3.0f);
    assert(near(renderer.MatrixGet(0)[12], 1.0f));
    assert(near(renderer.MatrixGet(0)[13], 2.0f));
    assert(near(renderer.MatrixGet(0)[14], 3.0f));

    renderer.MatrixPush();
    renderer.MatrixScale(2.0f, 2.0f, 2.0f);
    assert(near(renderer.MatrixGet(0)[0], 2.0f));
    renderer.MatrixPop();
    assert(near(renderer.MatrixGet(0)[0], 1.0f));
}

void testRotationMatrix() {
    LegacyMatrixAdapter renderer;
    renderer.MatrixMode(0);
    renderer.MatrixSetIdentity();
    renderer.MatrixRotate(1.57079632679f, 0.0f, 0.0f, 1.0f);
    assert(near(renderer.MatrixGet(0)[0], 0.0f));
    assert(near(renderer.MatrixGet(0)[1], 1.0f));
    assert(near(renderer.MatrixGet(0)[4], -1.0f));
    assert(near(renderer.MatrixGet(0)[5], 0.0f));
}

void testOpenGLLegacyEnums() {
    LegacyMatrixAdapter renderer;
    renderer.MatrixMode(0x1700);
    renderer.MatrixTranslate(4.0f, 5.0f, 6.0f);
    assert(near(renderer.MatrixGet(0x0BA6)[12], 4.0f));
    renderer.MatrixMode(0x1701);
    renderer.MatrixPerspective(60.0f, 1.0f, 0.1f, 100.0f);
    assert(near(renderer.MatrixGet(0x0BA7)[11], -1.0f));
    renderer.MatrixMode(0x1702);
    renderer.MatrixSetIdentity();
    assert(near(renderer.MatrixGet(0x0BA8)[0], 1.0f));
}

void testProjectionAndModeValidation() {
    LegacyMatrixAdapter renderer;
    renderer.MatrixMode(1);
    renderer.MatrixPerspective(90.0f, 1.0f, 0.1f, 100.0f);
    assert(near(renderer.MatrixGet(1)[11], -1.0f));

    bool threw = false;
    try {
        renderer.MatrixMode(99);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}
}

int main() {
    testLegacyMatrixCalls();
    testRotationMatrix();
    testProjectionAndModeValidation();
    testOpenGLLegacyEnums();
    return 0;
}
