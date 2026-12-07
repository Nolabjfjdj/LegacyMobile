#import "LegacyEngineBridge.h"
#include "Vec3.h"
#include "Random.h"
#include "AABB.h"
#include "../renderer/LegacyVertexBatch.h"
#include "../renderer/IOSRenderSubmission.h"
#include "../renderer/LegacyMatrixAdapter.h"
#include "../renderer/MetalClipSpace.h"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <vector>

static_assert(static_cast<int>(ios_renderer::LegacyPrimitive::TriangleList) == LegacyPrimitiveTypeTriangleList, "Primitive ABI mismatch");
static_assert(static_cast<int>(ios_renderer::LegacyPrimitive::TriangleStrip) == LegacyPrimitiveTypeTriangleStrip, "Primitive ABI mismatch");
static_assert(static_cast<int>(ios_renderer::LegacyPrimitive::TriangleFan) == LegacyPrimitiveTypeTriangleFan, "Primitive ABI mismatch");
static_assert(static_cast<int>(ios_renderer::LegacyPrimitive::QuadList) == LegacyPrimitiveTypeQuadList, "Primitive ABI mismatch");
static_assert(static_cast<int>(ios_renderer::LegacyPrimitive::LineList) == LegacyPrimitiveTypeLineList, "Primitive ABI mismatch");
static_assert(static_cast<int>(ios_renderer::LegacyPrimitive::LineStrip) == LegacyPrimitiveTypeLineStrip, "Primitive ABI mismatch");

static LegacyRenderBatchHandler gLegacyRenderBatchHandler;
static LegacyMatrixHandler gLegacyMatrixHandler;

@implementation LegacyEngineBridge

+ (void)setRenderBatchHandler:(nullable LegacyRenderBatchHandler)handler {
    @synchronized(self) {
        gLegacyRenderBatchHandler = [handler copy];
    }
}

+ (void)setMatrixHandler:(nullable LegacyMatrixHandler)handler {
    @synchronized(self) {
        gLegacyMatrixHandler = [handler copy];
    }
}

+ (nullable NSData *)prepareLegacyVertexData:(NSData *)legacyData
                                   primitive:(LegacyPrimitiveType)primitive
                            preparedPrimitive:(LegacyPrimitiveType *)preparedPrimitive {
    if (legacyData == nil || legacyData.length % 32 != 0) {
        return nil;
    }

    ios_renderer::LegacyPrimitive sourcePrimitive;
    switch (primitive) {
        case LegacyPrimitiveTypeTriangleList:
            sourcePrimitive = ios_renderer::LegacyPrimitive::TriangleList;
            break;
        case LegacyPrimitiveTypeTriangleStrip:
            sourcePrimitive = ios_renderer::LegacyPrimitive::TriangleStrip;
            break;
        case LegacyPrimitiveTypeTriangleFan:
            sourcePrimitive = ios_renderer::LegacyPrimitive::TriangleFan;
            break;
        case LegacyPrimitiveTypeQuadList:
            sourcePrimitive = ios_renderer::LegacyPrimitive::QuadList;
            break;
        case LegacyPrimitiveTypeLineList:
            sourcePrimitive = ios_renderer::LegacyPrimitive::LineList;
            break;
        case LegacyPrimitiveTypeLineStrip:
            sourcePrimitive = ios_renderer::LegacyPrimitive::LineStrip;
            break;
        default:
            return nil;
    }

    const std::size_t vertexCount = legacyData.length / 32;
    ios_renderer::PreparedVertexBatch batch;
    if (!ios_renderer::prepareLegacyVertexBatch(
            legacyData.bytes, vertexCount, sourcePrimitive, batch)) {
        return nil;
    }

    if (batch.vertices.size() >
        std::numeric_limits<std::size_t>::max() /
            sizeof(ios_renderer::LegacyVertex)) {
        return nil;
    }

    if (preparedPrimitive != nullptr) {
        *preparedPrimitive = static_cast<LegacyPrimitiveType>(batch.primitive);
    }

    const std::size_t outputLength =
        batch.vertices.size() * sizeof(ios_renderer::LegacyVertex);
    if (outputLength == 0) {
        return [NSData data];
    }
    return [NSData dataWithBytes:batch.vertices.data() length:outputLength];
}

+ (NSString *)runCoreSmokeTest {
    Vec3::CreateNewThreadStorage();
    AABB::CreateNewThreadStorage();
    Vec3 *vector = Vec3::newTemp(3.0, 4.0, 0.0);
    const double length = vector->length();
    Vec3 *translated = vector->add(1.0, -2.0, 3.0);
    const bool valid = std::fabs(length - 5.0) < 1e-9 &&
        std::fabs(translated->x - 4.0) < 1e-9 &&
        std::fabs(translated->y - 2.0) < 1e-9 &&
        std::fabs(translated->z - 3.0) < 1e-9;
    AABB *body = AABB::newTemp(0.0, 0.0, 0.0, 1.0, 2.0, 1.0);
    AABB *wall = AABB::newTemp(0.8, 0.0, 0.0, 1.8, 2.0, 1.0);
    const bool collisionValid = body->intersects(wall) &&
        !body->intersects(2.0, 0.0, 0.0, 3.0, 1.0, 1.0);
    AABB::ReleaseThreadStorage();
    Vec3::ReleaseThreadStorage();
    CRITICAL_SECTION lock;
    InitializeCriticalSection(&lock);
    EnterCriticalSection(&lock);
    LeaveCriticalSection(&lock);
    DeleteCriticalSection(&lock);
    const bool synchronizationValid = true;
    Random first(12345);
    Random second(12345);
    bool randomValid = true;
    for (int index = 0; index < 16; ++index) {
        if (first.nextInt(100000) != second.nextInt(100000)) {
            randomValid = false;
            break;
        }
    }

    ios_renderer::LegacyMatrixAdapter matrices;
    matrices.MatrixMode(0);
    matrices.MatrixSetIdentity();
    matrices.MatrixTranslate(1.0f, 2.0f, 3.0f);
    const float* modelView = matrices.MatrixGet(0);
    const bool modelViewValid =
        std::fabs(modelView[12] - 1.0f) < 1e-6f &&
        std::fabs(modelView[13] - 2.0f) < 1e-6f &&
        std::fabs(modelView[14] - 3.0f) < 1e-6f;
    matrices.MatrixMode(1);
    matrices.MatrixSetIdentity();
    matrices.MatrixPerspective(70.0f, 1.5f, 0.1f, 100.0f);
    const ios_renderer::Matrix4 metalProjection =
        ios_renderer::toMetalClipSpace(matrices.stacks().get(ios_renderer::MatrixMode::Projection));
    const bool projectionValid =
        std::isfinite(metalProjection[0]) &&
        std::isfinite(metalProjection[5]) &&
        std::fabs(metalProjection[11] + 1.0f) < 1e-6f;
    const bool matrixValid = modelViewValid && projectionValid;

    std::uint32_t rawVertices[32] = {};
    const float positions[4][3] = {
        {0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {1.0f, 1.0f, 0.0f},
        {0.0f, 1.0f, 0.0f}
    };
    const float uv[2] = {0.25f, 0.75f};
    for (int vertex = 0; vertex < 4; ++vertex) {
        const int base = vertex * 8;
        for (int component = 0; component < 3; ++component) {
            std::memcpy(&rawVertices[base + component],
                        &positions[vertex][component], sizeof(float));
        }
        for (int component = 0; component < 2; ++component) {
            std::memcpy(&rawVertices[base + 3 + component],
                        &uv[component], sizeof(float));
        }
        rawVertices[base + 5] = 0xff804020u;
        rawVertices[base + 6] = 0x007f0081u;
    }
    NSData *rawData = [NSData dataWithBytes:rawVertices length:sizeof(rawVertices)];
    LegacyPrimitiveType preparedPrimitive = LegacyPrimitiveTypeLineList;
    NSData *prepared = [self prepareLegacyVertexData:rawData
                                           primitive:LegacyPrimitiveTypeQuadList
                                    preparedPrimitive:&preparedPrimitive];
    const bool geometryValid = prepared != nil &&
        prepared.length == 6 * sizeof(ios_renderer::LegacyVertex) &&
        preparedPrimitive == LegacyPrimitiveTypeTriangleList;

    __block BOOL submissionCallbackInvoked = NO;
    [self setRenderBatchHandler:^BOOL(NSData *legacyData, LegacyPrimitiveType submittedPrimitive) {
        submissionCallbackInvoked =
            legacyData.length == sizeof(rawVertices) &&
            submittedPrimitive == LegacyPrimitiveTypeQuadList;
        return submissionCallbackInvoked;
    }];
    const bool submissionValid = LegacyMobileSubmitRenderBatch(
        rawVertices, 4, LegacyPrimitiveTypeQuadList, 0);
    [self setRenderBatchHandler:nil];

    if (valid && randomValid && collisionValid && synchronizationValid &&
        geometryValid && matrixValid && submissionValid && submissionCallbackInvoked) {
        return [NSString stringWithFormat:
            @"Legacy C++ core linked · Vec3 + Random + AABB + matrices + vertex preparation passed · length %.1f",
            length];
    }
    return @"Legacy C++ core linked · core or matrix check failed";
}

@end

extern "C" bool LegacyMobileSubmitRenderBatch(
    const void* vertices,
    std::size_t vertexCount,
    int primitiveType,
    int vertexType) {
    if (vertices == nullptr || vertexCount == 0 || vertexType != 0 ||
        primitiveType < LegacyPrimitiveTypeTriangleList ||
        primitiveType > LegacyPrimitiveTypeLineStrip ||
        vertexCount > std::numeric_limits<std::size_t>::max() / 32) {
        return false;
    }

    LegacyRenderBatchHandler handler = nil;
    @synchronized([LegacyEngineBridge class]) {
        handler = [gLegacyRenderBatchHandler copy];
    }
    if (handler == nil) {
        return false;
    }

    const std::size_t byteCount = vertexCount * 32;
    NSData *legacyData = [NSData dataWithBytes:vertices length:byteCount];
    return handler(legacyData, (LegacyPrimitiveType)primitiveType);
}


extern "C" void LegacyMobileSubmitMatrices(const float* modelView, const float* projection) {
    if (modelView == nullptr || projection == nullptr) return;

    LegacyMatrixHandler handler = nil;
    @synchronized([LegacyEngineBridge class]) {
        handler = [gLegacyMatrixHandler copy];
    }
    if (handler == nil) return;

    NSData *modelViewData = [NSData dataWithBytes:modelView length:16 * sizeof(float)];
    NSData *projectionData = [NSData dataWithBytes:projection length:16 * sizeof(float)];
    handler(modelViewData, projectionData);
}
