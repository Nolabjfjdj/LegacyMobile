#include "../IOSWorldPreamble.h"
#include "ChunkLighting.h"
#include "CompressedTileStorage.h"
#include "SparseLightStorage.h"

#include <cstdlib>

int main() {
    CompressedTileStorage::staticCtor();
    SparseLightStorage::staticCtor();

    CompressedTileStorage lowerBlocks(true);
    CompressedTileStorage upperBlocks(true);
    SparseLightStorage lowerSky(true, false);
    SparseLightStorage upperSky(true, true);
    int lightBlock[256] = {};
    lightBlock[1] = 2;
    lightBlock[2] = 3;
    lightBlock[3] = 4;

    upperBlocks.set(4, 72, 5, 1);
    lowerBlocks.set(4, 127, 5, 2);
    lowerBlocks.set(4, 50, 5, 3);

    const int remaining = ChunkLighting::recalculateSkyLightColumn(
        &lowerBlocks,
        &upperBlocks,
        &lowerSky,
        &upperSky,
        lightBlock,
        4,
        5,
        256,
        15
    );

    if (remaining != 6) {
        return EXIT_FAILURE;
    }
    if (upperSky.get(4, 72, 5) != 13) {
        return EXIT_FAILURE;
    }
    if (lowerSky.get(4, 127, 5) != 10) {
        return EXIT_FAILURE;
    }
    if (lowerSky.get(4, 50, 5) != 6) {
        return EXIT_FAILURE;
    }

    const int singleSectionRemaining = ChunkLighting::recalculateSkyLightColumn(
        &lowerBlocks,
        nullptr,
        &lowerSky,
        nullptr,
        lightBlock,
        4,
        5,
        128,
        15
    );
    if (singleSectionRemaining != 0) {
        return EXIT_FAILURE;
    }

    const int invalidUpper = ChunkLighting::recalculateSkyLightColumn(
        &lowerBlocks,
        nullptr,
        &lowerSky,
        nullptr,
        lightBlock,
        4,
        5,
        256,
        15
    );
    if (invalidUpper != -1) {
        return EXIT_FAILURE;
    }

    SparseLightStorage::tick();
    SparseLightStorage::tick();
    SparseLightStorage::tick();
    CompressedTileStorage::tick();
    CompressedTileStorage::tick();
    CompressedTileStorage::tick();
    return EXIT_SUCCESS;
}
