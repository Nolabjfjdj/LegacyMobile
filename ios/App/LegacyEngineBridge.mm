#import "LegacyEngineBridge.h"
#include "Vec3.h"
#include "Random.h"
#include "AABB.h"
#include "../renderer/LegacyVertexDecoder.h"
#include "../renderer/QuadTriangulation.h"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <vector>

@implementation LegacyEngineBridge

+ (nullable NSData *)prepareLegacyVertexData:(NSData *)legacyData
                                    quadList:(BOOL)quadList {
    if (legacyData == nil || legacyData.length % 32 != 0) {
        return nil;
    }

    const std::size_t vertexCount = legacyData.length / 32;
    std::vector<ios_renderer::LegacyVertex> decoded;
    if (!ios_renderer::decodeLegacyStandardVertices(
            legacyData.bytes, vertexCount, decoded)) {
        return nil;
    }

    if (quadList) {
        std::vector<ios_renderer::LegacyVertex> triangles;
        if (!ios_renderer::expandQuadListToTriangles(decoded, triangles)) {
            return nil;
        }
        decoded.swap(triangles);
    }

    if (decoded.size() >
        std::numeric_limits<std::size_t>::max() /
            sizeof(ios_renderer::LegacyVertex)) {
        return nil;
    }

    const std::size_t outputLength =
        decoded.size() * sizeof(ios_renderer::LegacyVertex);
    return [NSData dataWithBytes:decoded.data() length:outputLength];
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

    std::uint32_t rawVertices[32] = {};
    const float positions[3] = {0.0f, 1.0f, 0.0f};
    const float uv[2] = {0.25f, 0.75f};
    for (int index = 0; index < 3; ++index) {
        std::memcpy(&rawVertices[index], &positions[index], sizeof(float));
    }
    for (int index = 0; index < 2; ++index) {
        std::memcpy(&rawVertices[3 + index], &uv[index], sizeof(float));
    }
    rawVertices[5] = 0xff804020u;
    rawVertices[6] = 0x007f0081u;
    rawVertices[8] = 1u;
    rawVertices[16] = 1u;
    rawVertices[24] = 1u;
    rawVertices[13] = 0xff804020u;
    rawVertices[14] = 0x007f0081u;
    rawVertices[21] = 0xff804020u;
    rawVertices[22] = 0x007f0081u;
    rawVertices[29] = 0xff804020u;
    rawVertices[30] = 0x007f0081u;
    NSData *rawData = [NSData dataWithBytes:rawVertices length:sizeof(rawVertices)];
    NSData *prepared = [self prepareLegacyVertexData:rawData quadList:YES];
    const bool geometryValid = prepared != nil &&
        prepared.length == 6 * sizeof(ios_renderer::LegacyVertex);

    if (valid && randomValid && collisionValid && synchronizationValid &&
        geometryValid) {
        return [NSString stringWithFormat:
            @"Legacy C++ core linked · Vec3 + Random + AABB + vertex preparation passed · length %.1f",
            length];
    }
    return @"Legacy C++ core linked · core check failed";
}

@end
