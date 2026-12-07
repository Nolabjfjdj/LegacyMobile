#include <metal_stdlib>
using namespace metal;

struct LegacyVertex {
    packed_float3 position;
    packed_float2 uv;
    packed_float4 color;
    packed_float3 normal;
};

struct LegacyMatrixUniforms {
    float4x4 modelView;
    float4x4 projection;
};

struct VoxelVertexOut {
    float4 position [[position]];
    float4 color;
};

vertex VoxelVertexOut vertex_main(
    uint vertexID [[vertex_id]],
    const device LegacyVertex *vertices [[buffer(0)]],
    constant LegacyMatrixUniforms& uniforms [[buffer(1)]]) {
    VoxelVertexOut out;
    const LegacyVertex currentVertex = vertices[vertexID];
    const float4 viewPosition = uniforms.modelView * float4(currentVertex.position, 1.0);
    out.position = uniforms.projection * viewPosition;
    out.color = float4(currentVertex.color);
    return out;
}

fragment float4 fragment_main(VoxelVertexOut in [[stage_in]]) {
    return in.color;
}
