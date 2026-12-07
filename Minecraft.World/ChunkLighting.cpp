#include "stdafx.h"
#include "ChunkLighting.h"
#include "ChunkSectionStorage.h"
#include "CompressedTileStorage.h"
#include "SparseLightStorage.h"

namespace ChunkLighting {
int recalculateSkyLightColumn(
    CompressedTileStorage *lowerBlocks,
    CompressedTileStorage *upperBlocks,
    SparseLightStorage *lowerSkyLight,
    SparseLightStorage *upperSkyLight,
    const int *lightBlock,
    int x,
    int z,
    int maxBuildHeight,
    int initialBrightness
) {
    if (!lowerBlocks || !lowerSkyLight || !lightBlock ||
        x < 0 || x >= 16 || z < 0 || z >= 16 ||
        maxBuildHeight <= 0 || maxBuildHeight > 256) {
        return -1;
    }
    if (maxBuildHeight > 128 && (!upperBlocks || !upperSkyLight)) {
        return -1;
    }

    int brightness = initialBrightness;
    int y = maxBuildHeight - 1;
    do {
        CompressedTileStorage *blocks = ChunkSectionStorage::blocks(
            lowerBlocks, upperBlocks, y, 128
        );
        SparseLightStorage *skyLight = ChunkSectionStorage::section(
            lowerSkyLight, upperSkyLight, y, 128
        );
        const int localY = ChunkSectionStorage::localY(y, 128);
        brightness -= lightBlock[blocks->get(x, localY, z) & 0xff];
        if (brightness > 0) {
            skyLight->set(x, localY, z, brightness);
        }
        --y;
    } while (y > 0 && brightness > 0);

    return brightness;
}
}
