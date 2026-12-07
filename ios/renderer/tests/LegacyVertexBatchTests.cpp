#include "../LegacyVertexBatch.h"

#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>

namespace {

void writeFloat(std::uint32_t* words, std::size_t index, float value) {
    std::memcpy(&words[index], &value, sizeof(value));
}

std::vector<std::uint32_t> makeVertices(std::size_t count) {
    std::vector<std::uint32_t> words(count * 8, 0);
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        const std::size_t base = vertex * 8;
        writeFloat(words.data(), base, static_cast<float>(vertex));
        writeFloat(words.data(), base + 1, 0.0f);
        writeFloat(words.data(), base + 2, 0.0f);
        writeFloat(words.data(), base + 3, 0.0f);
        writeFloat(words.data(), base + 4, 0.0f);
        words[base + 5] = 0xffffffffu;
        words[base + 6] = 0x00007f00u;
    }
    return words;
}

}

int main() {
    ios_renderer::PreparedVertexBatch batch;
    const auto quad = makeVertices(4);

    assert(ios_renderer::prepareLegacyVertexBatch(
        quad.data(), 4, ios_renderer::LegacyPrimitive::QuadList, batch));
    assert(batch.primitive == ios_renderer::LegacyPrimitive::TriangleList);
    assert(batch.vertices.size() == 6);
    assert(batch.vertices[0].position[0] == 0.0f);
    assert(batch.vertices[1].position[0] == 1.0f);
    assert(batch.vertices[2].position[0] == 2.0f);
    assert(batch.vertices[3].position[0] == 0.0f);
    assert(batch.vertices[4].position[0] == 2.0f);
    assert(batch.vertices[5].position[0] == 3.0f);

    const auto triangles = makeVertices(3);
    assert(ios_renderer::prepareLegacyVertexBatch(
        triangles.data(), 3, ios_renderer::LegacyPrimitive::TriangleList, batch));
    assert(batch.primitive == ios_renderer::LegacyPrimitive::TriangleList);
    assert(batch.vertices.size() == 3);

    const auto fan = makeVertices(5);
    assert(ios_renderer::prepareLegacyVertexBatch(
        fan.data(), 5, ios_renderer::LegacyPrimitive::TriangleFan, batch));
    assert(batch.primitive == ios_renderer::LegacyPrimitive::TriangleList);
    assert(batch.vertices.size() == 9);
    assert(batch.vertices[0].position[0] == 0.0f);
    assert(batch.vertices[1].position[0] == 1.0f);
    assert(batch.vertices[2].position[0] == 2.0f);
    assert(batch.vertices[3].position[0] == 0.0f);
    assert(batch.vertices[4].position[0] == 2.0f);
    assert(batch.vertices[5].position[0] == 3.0f);

    const auto lines = makeVertices(2);
    assert(ios_renderer::prepareLegacyVertexBatch(
        lines.data(), 2, ios_renderer::LegacyPrimitive::LineList, batch));
    assert(batch.primitive == ios_renderer::LegacyPrimitive::LineList);
    assert(batch.vertices.size() == 2);

    assert(!ios_renderer::prepareLegacyVertexBatch(
        triangles.data(), 2, ios_renderer::LegacyPrimitive::TriangleList, batch));
    assert(!ios_renderer::prepareLegacyVertexBatch(
        lines.data(), 1, ios_renderer::LegacyPrimitive::LineList, batch));
    assert(!ios_renderer::prepareLegacyVertexBatch(
        nullptr, 4, ios_renderer::LegacyPrimitive::QuadList, batch));

    assert(ios_renderer::prepareLegacyVertexBatch(
        nullptr, 0, ios_renderer::LegacyPrimitive::TriangleList, batch));
    assert(batch.vertices.empty());

    assert(ios_renderer::prepareLegacyVertexBatch(
        nullptr, 0, ios_renderer::LegacyPrimitive::QuadList, batch));
    assert(batch.primitive == ios_renderer::LegacyPrimitive::TriangleList);
    assert(batch.vertices.empty());

    assert(!ios_renderer::prepareLegacyVertexBatch(
        triangles.data(), 3, static_cast<ios_renderer::LegacyPrimitive>(99), batch));

    return 0;
}
