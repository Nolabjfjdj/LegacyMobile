#include "stdafx.h"
#include "ChunkHeightmap.h"
#include "CompressedTileStorage.h"
#include "ChunkSectionStorage.h"

namespace ChunkHeightmap {
int recalculate(
    CompressedTileStorage *lowerBlocks,
    CompressedTileStorage *upperBlocks,
    const int *lightBlock,
    int maxBuildHeight,
    unsigned char *heightmap
) {
    if (!lowerBlocks || !lightBlock || !heightmap || maxBuildHeight <= 0) {
        return -1;
    }

    const int sectionHeight = 128;
    if (maxBuildHeight > sectionHeight * 2) {
        return -1;
    }
    if (maxBuildHeight > sectionHeight && !upperBlocks) {
        return -1;
    }

    int minimumHeight = maxBuildHeight - 1;
    for (int x = 0; x < 16; ++x) {
        for (int z = 0; z < 16; ++z) {
            int y = maxBuildHeight - 1;
            while (y > 0) {
                const int blockY = y - 1;
                CompressedTileStorage *blocks = ChunkSectionStorage::blocks(
                    lowerBlocks, upperBlocks, blockY, sectionHeight
                );
                const int localY = ChunkSectionStorage::localY(blockY, sectionHeight);
                const int tile = blocks->get(x, localY, z) & 0xff;
                if (lightBlock[tile] != 0) {
                    break;
                }

                --y;
            }

            heightmap[(z << 4) | x] = static_cast<unsigned char>(y);
            if (y < minimumHeight) {
                minimumHeight = y;
            }
        }
    }

    return minimumHeight;
}
}
