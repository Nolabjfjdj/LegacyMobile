#include "../LegacyVertexDecoder.h"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

using ios_renderer::LegacyVertex;
using ios_renderer::decodeLegacyStandardVertices;

namespace {

bool near(float left, float right) {
    return std::fabs(left - right) < 0.0001f;
}

void writeFloat(std::uint32_t* words, std::size_t index, float value) {
    std::memcpy(&words[index], &value, sizeof(value));
}

void testStandardVertexLayout() {
    std::uint32_t words[8]{};
    writeFloat(words, 0, 1.25f);
    writeFloat(words, 1, -2.5f);
    writeFloat(words, 2, 3.75f);
    writeFloat(words, 3, 0.5f);
    writeFloat(words, 4, 0.25f);
    words[5] = 0x804020ffu;
    words[6] = 0x007fff81u;

    std::vector<LegacyVertex> decoded;
    assert(decodeLegacyStandardVertices(words, 1, decoded));
    assert(decoded.size() == 1);
    const LegacyVertex& vertex = decoded.front();
    assert(near(vertex.position[0], 1.25f));
    assert(near(vertex.position[1], -2.5f));
    assert(near(vertex.position[2], 3.75f));
    assert(near(vertex.uv[0], 0.5f));
    assert(near(vertex.uv[1], 0.25f));
    assert(near(vertex.color[0], 128.0f / 255.0f));
    assert(near(vertex.color[1], 64.0f / 255.0f));
    assert(near(vertex.color[2], 32.0f / 255.0f));
    assert(near(vertex.color[3], 1.0f));
    assert(near(vertex.normal[0], -127.0f / 127.0f));
    assert(near(vertex.normal[1], 127.0f / 127.0f));
    assert(near(vertex.normal[2], 0.0f));
}

void testEmptyAndInvalidInput() {
    std::vector<LegacyVertex> decoded(1);
    assert(decodeLegacyStandardVertices(nullptr, 0, decoded));
    assert(decoded.empty());
    assert(!decodeLegacyStandardVertices(nullptr, 1, decoded));
    assert(decoded.empty());
}

}

int main() {
    testStandardVertexLayout();
    testEmptyAndInvalidInput();
    return 0;
}
