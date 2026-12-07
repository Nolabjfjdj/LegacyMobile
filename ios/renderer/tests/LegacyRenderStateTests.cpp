#include "../LegacyRenderState.h"

#include <cmath>

using namespace ios_renderer;

int main() {
    LegacyRenderStateAdapter state;
    if (state.state().depthWriteEnabled != true) return 1;
    if (!state.setDepthFunction(5)) return 2;
    if (state.state().depthFunction != LegacyCompareFunction::Greater) return 3;
    if (state.setDepthFunction(99)) return 4;

    if (!state.setBlendFunction(5, 6)) return 5;
    if (state.state().sourceBlend != LegacyBlendFactor::SourceAlpha) return 6;
    if (state.state().destinationBlend != LegacyBlendFactor::OneMinusSourceAlpha) return 7;
    if (state.setBlendFunction(5, 999)) return 8;
    if (state.state().sourceBlend != LegacyBlendFactor::SourceAlpha) return 9;

    state.setDepthTestEnabled(true);
    state.setDepthWriteEnabled(false);
    state.setBlendEnabled(true);
    state.setCullEnabled(true);
    state.setClockwiseFrontFace(true);
    state.setAlphaTestEnabled(true);
    if (!state.setAlphaFunction(4, 0.25f)) return 10;
    state.setColorWriteEnabled(true, false, true, false);
    state.setFogEnabled(true);
    state.setFogMode(2);
    state.setFogNear(4.0f);
    state.setFogFar(64.0f);
    state.setFogDensity(0.125f);
    state.setFogColor(0.1f, 0.2f, 0.3f);

    const LegacyRenderState& result = state.state();
    if (!result.depthTestEnabled || result.depthWriteEnabled || !result.blendEnabled ||
        !result.cullEnabled || !result.clockwiseFrontFace || !result.alphaTestEnabled) return 11;
    if (result.alphaFunction != LegacyCompareFunction::LessEqual ||
        std::fabs(result.alphaReference - 0.25f) > 1e-6f) return 12;
    if (result.colorWriteMask != 0x05) return 13;
    if (!result.fogEnabled || result.fogMode != 2 ||
        std::fabs(result.fogNear - 4.0f) > 1e-6f ||
        std::fabs(result.fogFar - 64.0f) > 1e-6f ||
        std::fabs(result.fogDensity - 0.125f) > 1e-6f) return 14;
    if (std::fabs(result.fogRed - 0.1f) > 1e-6f ||
        std::fabs(result.fogGreen - 0.2f) > 1e-6f ||
        std::fabs(result.fogBlue - 0.3f) > 1e-6f) return 15;

    state.setFogDensity(-1.0f);
    state.setFogColor(0.0f, NAN, 0.0f);
    if (std::fabs(state.state().fogDensity - 0.125f) > 1e-6f ||
        std::fabs(state.state().fogGreen - 0.2f) > 1e-6f) return 16;
    return 0;
}
