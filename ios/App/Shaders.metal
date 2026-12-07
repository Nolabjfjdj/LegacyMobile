#include <metal_stdlib>
using namespace metal;

struct LegacyVertex {
    packed_float3 position;
    packed_float2 uv;
    packed_float4 color;
    packed_float3 normal;
};

struct VoxelVertexOut {
    float4 position [[position]];
    float4 color;
};

vertex VoxelVertexOut vertex_main(
    uint vertexID [[vertex_id]],
    const device LegacyVertex *vertices [[buffer(0)]]) {
    VoxelVertexOut out;
    const LegacyVertex currentVertex = vertices[vertexID];
    out.position = float4(currentVertex.position, 1.0);
    out.color = float4(currentVertex.color);
    return out;
}

fragment float4 fragment_main(VoxelVertexOut in [[stage_in]]) {
    return in.color;
}
