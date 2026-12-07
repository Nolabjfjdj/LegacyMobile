#include "../IOSWorldPreamble.h"
#include "ChunkHeightmap.h"
#include "CompressedTileStorage.h"

#include <cstdlib>

int main() {
    CompressedTileStorage::staticCtor();

    CompressedTileStorage lower(true);
    CompressedTileStorage upper(true);
    int lightBlock[4096] = {};
    unsigned char heightmap[16 * 16] = {};

    lightBlock[1] = 1;
    lower.set(1, 40, 2, 1);
    lower.set(2, 127, 2, 1);
    upper.set(3, 0, 2, 1);
    upper.set(4, 72, 2, 1);

    const int minimumHeight = ChunkHeightmap::recalculate(
        &lower,
        &upper,
        lightBlock,
        256,
        heightmap
    );

    if (minimumHeight != 0) {
        return EXIT_FAILURE;
    }
    if (heightmap[(2 << 4) | 1] != 41) {
        return EXIT_FAILURE;
    }
    if (heightmap[(2 << 4) | 2] != 128) {
        return EXIT_FAILURE;
    }
    if (heightmap[(2 << 4) | 3] != 129) {
        return EXIT_FAILURE;
    }
    if (heightmap[(2 << 4) | 4] != 201) {
        return EXIT_FAILURE;
    }
    if (heightmap[0] != 0) {
        return EXIT_FAILURE;
    }

    const int invalidHeight = ChunkHeightmap::recalculate(
        &lower,
        nullptr,
        lightBlock,
        256,
        heightmap
    );
    if (invalidHeight != -1) {
        return EXIT_FAILURE;
    }

    const int unsupportedHeight = ChunkHeightmap::recalculate(
        &lower,
        &upper,
        lightBlock,
        257,
        heightmap
    );
    if (unsupportedHeight != -1) {
        return EXIT_FAILURE;
    }

    const int singleSectionHeight = ChunkHeightmap::recalculate(
        &lower,
        nullptr,
        lightBlock,
        128,
        heightmap
    );
    if (singleSectionHeight != 0 || heightmap[(2 << 4) | 1] != 41) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
