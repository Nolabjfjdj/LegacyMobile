#pragma once

class CompressedTileStorage;
class SparseLightStorage;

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
);
}
