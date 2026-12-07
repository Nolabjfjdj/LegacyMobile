#include "../LegacyRenderSubmission.h"

#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>

using ios_renderer::LegacyPrimitive;
using ios_renderer::LegacyRenderVertexType;
using ios_renderer::PreparedVertexBatch;
using ios_renderer::prepareLegacyRenderSubmission;

static std::vector<std::uint32_t> makeVertices(std::size_t count) {
    std::vector<std::uint32_t> words(count * 8, 0);
    for (std::size_t i = 0; i < count; ++i) {
        const float position[3] = {
            static_cast<float>(i), 0.0f, 0.0f
        };
        std::memcpy(&words[i * 8], position, sizeof(position));
        words[i * 8 + 5] = 0xffffffffu;
    }
    return words;
}

int main() {
    const auto triangle = makeVertices(3);
    PreparedVertexBatch batch;

    assert(prepareLegacyRenderSubmission(
        triangle.data(), 3, 0,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.primitive == LegacyPrimitive::TriangleList);
    assert(batch.vertices.size() == 3);

    const auto quad = makeVertices(4);
    assert(prepareLegacyRenderSubmission(
        quad.data(), 4, 3,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.primitive == LegacyPrimitive::TriangleList);
    assert(batch.vertices.size() == 6);

    const auto strip = makeVertices(4);
    assert(prepareLegacyRenderSubmission(
        strip.data(), 4, 1,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.primitive == LegacyPrimitive::TriangleStrip);
    assert(batch.vertices.size() == 4);

    const auto fan = makeVertices(3);
    assert(prepareLegacyRenderSubmission(
        fan.data(), 3, 2,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.primitive == LegacyPrimitive::TriangleList);
    assert(batch.vertices.size() == 3);

    const auto lines = makeVertices(2);
    assert(prepareLegacyRenderSubmission(
        lines.data(), 2, 4,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.primitive == LegacyPrimitive::LineList);

    assert(prepareLegacyRenderSubmission(
        lines.data(), 2, 5,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.primitive == LegacyPrimitive::LineStrip);

    for (int vertexType = 1;
         vertexType < static_cast<int>(LegacyRenderVertexType::Count);
         ++vertexType) {
        assert(!prepareLegacyRenderSubmission(
            triangle.data(), 3, 0, vertexType, batch));
        assert(batch.vertices.empty());
    }

    assert(!prepareLegacyRenderSubmission(
        triangle.data(), 3, 6,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.vertices.empty());

    assert(!prepareLegacyRenderSubmission(
        triangle.data(), 2, 0,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.vertices.empty());

    assert(!prepareLegacyRenderSubmission(
        nullptr, 3, 0,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.vertices.empty());

    assert(prepareLegacyRenderSubmission(
        nullptr, 0, 3,
        static_cast<int>(LegacyRenderVertexType::Standard), batch));
    assert(batch.primitive == LegacyPrimitive::TriangleList);
    assert(batch.vertices.empty());

    return 0;
}
