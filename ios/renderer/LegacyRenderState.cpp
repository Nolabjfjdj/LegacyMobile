#include "LegacyRenderState.h"

#include <cmath>

namespace ios_renderer {

bool decodeLegacyCompareFunction(int value, LegacyCompareFunction& result) {
    switch (value) {
        case 1: result = LegacyCompareFunction::Never; return true;
        case 2: result = LegacyCompareFunction::Less; return true;
        case 3: result = LegacyCompareFunction::Equal; return true;
        case 4: result = LegacyCompareFunction::LessEqual; return true;
        case 5: result = LegacyCompareFunction::Greater; return true;
        case 6: result = LegacyCompareFunction::NotEqual; return true;
        case 7: result = LegacyCompareFunction::GreaterEqual; return true;
        case 8: result = LegacyCompareFunction::Always; return true;
        default: return false;
    }
}

bool decodeLegacyBlendFactor(int value, LegacyBlendFactor& result) {
    switch (value) {
        case 1: result = LegacyBlendFactor::Zero; return true;
        case 2: result = LegacyBlendFactor::One; return true;
        case 3: result = LegacyBlendFactor::SourceColor; return true;
        case 4: result = LegacyBlendFactor::OneMinusSourceColor; return true;
        case 5: result = LegacyBlendFactor::SourceAlpha; return true;
        case 6: result = LegacyBlendFactor::OneMinusSourceAlpha; return true;
        case 7: result = LegacyBlendFactor::DestinationAlpha; return true;
        case 8: result = LegacyBlendFactor::OneMinusDestinationAlpha; return true;
        case 9: result = LegacyBlendFactor::DestinationColor; return true;
        case 10: result = LegacyBlendFactor::OneMinusDestinationColor; return true;
        case 11: result = LegacyBlendFactor::SourceAlphaSaturate; return true;
        case 14: result = LegacyBlendFactor::BlendColor; return true;
        case 15: result = LegacyBlendFactor::OneMinusBlendColor; return true;
        default: return false;
    }
}

const LegacyRenderState& LegacyRenderStateAdapter::state() const { return state_; }
void LegacyRenderStateAdapter::setDepthTestEnabled(bool enabled) { state_.depthTestEnabled = enabled; }
void LegacyRenderStateAdapter::setDepthWriteEnabled(bool enabled) { state_.depthWriteEnabled = enabled; }

bool LegacyRenderStateAdapter::setDepthFunction(int value) {
    return decodeLegacyCompareFunction(value, state_.depthFunction);
}

void LegacyRenderStateAdapter::setBlendEnabled(bool enabled) { state_.blendEnabled = enabled; }

bool LegacyRenderStateAdapter::setBlendFunction(int source, int destination) {
    LegacyBlendFactor nextSource;
    LegacyBlendFactor nextDestination;
    if (!decodeLegacyBlendFactor(source, nextSource) ||
        !decodeLegacyBlendFactor(destination, nextDestination)) return false;
    state_.sourceBlend = nextSource;
    state_.destinationBlend = nextDestination;
    return true;
}

void LegacyRenderStateAdapter::setCullEnabled(bool enabled) { state_.cullEnabled = enabled; }
void LegacyRenderStateAdapter::setClockwiseFrontFace(bool clockwise) { state_.clockwiseFrontFace = clockwise; }
void LegacyRenderStateAdapter::setAlphaTestEnabled(bool enabled) { state_.alphaTestEnabled = enabled; }

bool LegacyRenderStateAdapter::setAlphaFunction(int function, float reference) {
    LegacyCompareFunction nextFunction;
    if (!std::isfinite(reference) || !decodeLegacyCompareFunction(function, nextFunction)) return false;
    state_.alphaFunction = nextFunction;
    state_.alphaReference = reference;
    return true;
}

void LegacyRenderStateAdapter::setColorWriteEnabled(bool red, bool green, bool blue, bool alpha) {
    state_.colorWriteMask = static_cast<std::uint8_t>(
        (red ? 0x01 : 0) | (green ? 0x02 : 0) | (blue ? 0x04 : 0) | (alpha ? 0x08 : 0));
}

void LegacyRenderStateAdapter::setFogEnabled(bool enabled) { state_.fogEnabled = enabled; }
void LegacyRenderStateAdapter::setFogMode(int mode) { state_.fogMode = mode; }
void LegacyRenderStateAdapter::setFogNear(float distance) {
    if (std::isfinite(distance)) state_.fogNear = distance;
}
void LegacyRenderStateAdapter::setFogFar(float distance) {
    if (std::isfinite(distance)) state_.fogFar = distance;
}
void LegacyRenderStateAdapter::setFogDensity(float density) {
    if (std::isfinite(density) && density >= 0.0f) state_.fogDensity = density;
}
void LegacyRenderStateAdapter::setFogColor(float red, float green, float blue) {
    if (!std::isfinite(red) || !std::isfinite(green) || !std::isfinite(blue)) return;
    state_.fogRed = red;
    state_.fogGreen = green;
    state_.fogBlue = blue;
}

}
