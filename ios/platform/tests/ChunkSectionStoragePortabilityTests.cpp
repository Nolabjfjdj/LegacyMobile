#include "../IOSWorldPreamble.h"
#include "ChunkSectionStorage.h"
#include "SparseLightStorage.h"

#include <cstdlib>

int main() {
    CompressedTileStorage::staticCtor();
    SparseDataStorage::staticCtor();
    SparseLightStorage::staticCtor();

    int lowerLight = 1;
    int upperLight = 2;
    if (ChunkSectionStorage::section(&lowerLight, &upperLight, 127, 128) != &lowerLight ||
        ChunkSectionStorage::section(&lowerLight, &upperLight, 128, 128) != &upperLight ||
        ChunkSectionStorage::section(&lowerLight, &upperLight, 255, 128) != &upperLight) {
        return EXIT_FAILURE;
    }

    CompressedTileStorage lowerBlocks(true);
    CompressedTileStorage upperBlocks(true);
    SparseDataStorage lowerData(true);
    SparseDataStorage upperData(true);
    SparseLightStorage lowerSky(true, false);
    SparseLightStorage upperSky(true, true);

    ChunkSectionStorage::section(&lowerSky, &upperSky, 127, 128)->set(
        1, ChunkSectionStorage::localY(127, 128), 2, 7
    );
    ChunkSectionStorage::section(&lowerSky, &upperSky, 128, 128)->set(
        1, ChunkSectionStorage::localY(128, 128), 2, 11
    );
    if (lowerSky.get(1, 127, 2) != 7 || upperSky.get(1, 0, 2) != 11) {
        return EXIT_FAILURE;
    }

    if (ChunkSectionStorage::blocks(&lowerBlocks, &upperBlocks, 127, 128) != &lowerBlocks) {
        return EXIT_FAILURE;
    }
    if (ChunkSectionStorage::blocks(&lowerBlocks, &upperBlocks, 128, 128) != &upperBlocks) {
        return EXIT_FAILURE;
    }
    if (ChunkSectionStorage::data(&lowerData, &upperData, 127, 128) != &lowerData) {
        return EXIT_FAILURE;
    }
    if (ChunkSectionStorage::data(&lowerData, &upperData, 128, 128) != &upperData) {
        return EXIT_FAILURE;
    }
    if (ChunkSectionStorage::localY(127, 128) != 127 ||
        ChunkSectionStorage::localY(128, 128) != 0 ||
        ChunkSectionStorage::localY(255, 128) != 127) {
        return EXIT_FAILURE;
    }

    ChunkSectionStorage::blocks(&lowerBlocks, &upperBlocks, 127, 128)->set(
        1, ChunkSectionStorage::localY(127, 128), 2, 5
    );
    ChunkSectionStorage::blocks(&lowerBlocks, &upperBlocks, 128, 128)->set(
        1, ChunkSectionStorage::localY(128, 128), 2, 6
    );
    ChunkSectionStorage::data(&lowerData, &upperData, 127, 128)->set(
        1, ChunkSectionStorage::localY(127, 128), 2, 3
    );
    ChunkSectionStorage::data(&lowerData, &upperData, 128, 128)->set(
        1, ChunkSectionStorage::localY(128, 128), 2, 4
    );

    if (lowerBlocks.get(1, 127, 2) != 5 || upperBlocks.get(1, 0, 2) != 6 ||
        lowerData.get(1, 127, 2) != 3 || upperData.get(1, 0, 2) != 4) {
        return EXIT_FAILURE;
    }

    if (ChunkSectionStorage::blocks(&lowerBlocks, &upperBlocks, 127, 128)
            ->isRenderChunkEmpty(112) ||
        ChunkSectionStorage::blocks(&lowerBlocks, &upperBlocks, 128, 128)
            ->isRenderChunkEmpty(0) ||
        !ChunkSectionStorage::blocks(&lowerBlocks, &upperBlocks, 128, 128)
            ->isRenderChunkEmpty(16)) {
        return EXIT_FAILURE;
    }

    CompressedTileStorage::tick();
    CompressedTileStorage::tick();
    CompressedTileStorage::tick();
    SparseDataStorage::tick();
    SparseDataStorage::tick();
    SparseDataStorage::tick();
    SparseLightStorage::tick();
    SparseLightStorage::tick();
    SparseLightStorage::tick();

    return EXIT_SUCCESS;
}
