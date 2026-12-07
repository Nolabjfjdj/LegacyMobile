#pragma once

class CompressedTileStorage;

namespace ChunkHeightmap {
int recalculate(
    CompressedTileStorage *lowerBlocks,
    CompressedTileStorage *upperBlocks,
    const int *lightBlock,
    int maxBuildHeight,
    unsigned char *heightmap
);
}
