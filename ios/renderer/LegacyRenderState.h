#pragma once

#include <cstdint>

namespace ios_renderer {

enum class LegacyCompareFunction : std::uint8_t {
    Never,
    Less,
    Equal,
    LessEqual,
    Greater,
    NotEqual,
    GreaterEqual,
    Always
};

enum class LegacyBlendFactor : std::uint8_t {
    Zero,
    One,
    SourceColor,
    OneMinusSourceColor,
    SourceAlpha,
    OneMinusSourceAlpha,
    DestinationAlpha,
    OneMinusDestinationAlpha,
    DestinationColor,
    OneMinusDestinationColor,
    SourceAlphaSaturate,
    BlendColor,
    OneMinusBlendColor
};

struct LegacyRenderState {
    bool depthTestEnabled = false;
    bool depthWriteEnabled = true;
    LegacyCompareFunction depthFunction = LegacyCompareFunction::LessEqual;
    bool blendEnabled = false;
    LegacyBlendFactor sourceBlend = LegacyBlendFactor::One;
    LegacyBlendFactor destinationBlend = LegacyBlendFactor::Zero;
    bool cullEnabled = false;
    bool clockwiseFrontFace = false;
    bool alphaTestEnabled = false;
    LegacyCompareFunction alphaFunction = LegacyCompareFunction::Always;
    float alphaReference = 0.0f;
    std::uint8_t colorWriteMask = 0x0f;
    bool fogEnabled = false;
    int fogMode = 0;
    float fogNear = 0.0f;
    float fogFar = 1.0f;
    float fogDensity = 1.0f;
    float fogRed = 0.0f;
    float fogGreen = 0.0f;
    float fogBlue = 0.0f;
};

bool decodeLegacyCompareFunction(int value, LegacyCompareFunction& result);
bool decodeLegacyBlendFactor(int value, LegacyBlendFactor& result);

class LegacyRenderStateAdapter {
public:
    const LegacyRenderState& state() const;

    void setDepthTestEnabled(bool enabled);
    void setDepthWriteEnabled(bool enabled);
    bool setDepthFunction(int value);
    void setBlendEnabled(bool enabled);
    bool setBlendFunction(int source, int destination);
    void setCullEnabled(bool enabled);
    void setClockwiseFrontFace(bool clockwise);
    void setAlphaTestEnabled(bool enabled);
    bool setAlphaFunction(int function, float reference);
    void setColorWriteEnabled(bool red, bool green, bool blue, bool alpha);
    void setFogEnabled(bool enabled);
    void setFogMode(int mode);
    void setFogNear(float distance);
    void setFogFar(float distance);
    void setFogDensity(float density);
    void setFogColor(float red, float green, float blue);

private:
    LegacyRenderState state_;
};

}
