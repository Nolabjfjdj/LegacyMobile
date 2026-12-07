#include "LegacyVertexDecoder.h"

#include <cstdint>
#include <cstring>
#include <limits>

namespace ios_renderer {
namespace {

constexpr std::size_t kLegacyVertexStride = 8 * sizeof(std::uint32_t);

float readFloat(const std::uint8_t* bytes, std::size_t word) {
    float value = 0.0f;
    std::memcpy(&value, bytes + word * sizeof(std::uint32_t), sizeof(value));
    return value;
}

std::uint32_t readWord(const std::uint8_t* bytes, std::size_t word) {
    std::uint32_t value = 0;
    std::memcpy(&value, bytes + word * sizeof(value), sizeof(value));
    return value;
}

float decodeColor(std::uint32_t color, unsigned int shift) {
    return static_cast<float>((color >> shift) & 0xffu) / 255.0f;
}

float decodeNormal(std::uint32_t normal, unsigned int shift) {
    const std::uint32_t raw = (normal >> shift) & 0xffu;
    const int component = raw < 0x80u ? static_cast<int>(raw)
                                     : static_cast<int>(raw) - 0x100;
    const float value = static_cast<float>(component) / 127.0f;
    return value < -1.0f ? -1.0f : value;
}

}

bool decodeLegacyStandardVertices(const void* source, std::size_t vertexCount,
                                  std::vector<LegacyVertex>& destination) {
    destination.clear();
    if (vertexCount == 0) return true;
    if (source == nullptr ||
        vertexCount > std::numeric_limits<std::size_t>::max() / kLegacyVertexStride) {
        return false;
    }

    const auto* bytes = static_cast<const std::uint8_t*>(source);
    destination.reserve(vertexCount);

    for (std::size_t index = 0; index < vertexCount; ++index) {
        const std::uint8_t* vertex = bytes + index * kLegacyVertexStride;
        const std::uint32_t color = readWord(vertex, 5);
        const std::uint32_t normal = readWord(vertex, 6);

        LegacyVertex decoded{};
        decoded.position[0] = readFloat(vertex, 0);
        decoded.position[1] = readFloat(vertex, 1);
        decoded.position[2] = readFloat(vertex, 2);
        decoded.uv[0] = readFloat(vertex, 3);
        decoded.uv[1] = readFloat(vertex, 4);
        decoded.color[0] = decodeColor(color, 24);
        decoded.color[1] = decodeColor(color, 16);
        decoded.color[2] = decodeColor(color, 8);
        decoded.color[3] = decodeColor(color, 0);
        decoded.normal[0] = decodeNormal(normal, 0);
        decoded.normal[1] = decodeNormal(normal, 8);
        decoded.normal[2] = decodeNormal(normal, 16);
        destination.push_back(decoded);
    }

    return true;
}

}
