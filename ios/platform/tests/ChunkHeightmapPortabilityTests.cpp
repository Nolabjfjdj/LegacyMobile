#include "../IOSWorldPreamble.h"
#include "ChunkHeightmap.h"
#include "CompressedTileStorage.h"

#include <cstdlib>
#include <cstdio>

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
        std::fprintf(stderr, "minimumHeight: %d\\n", minimumHeight);
        return 10;
    }
    if (heightmap[(2 << 4) | 1] != 41) {
        std::fprintf(stderr, "height x1: %u\\n", heightmap[(2 << 4) | 1]);
        return 11;
    }
    if (heightmap[(2 << 4) | 2] != 128) {
        std::fprintf(stderr, "height x2: %u\\n", heightmap[(2 << 4) | 2]);
        return 12;
    }
    if (heightmap[(2 << 4) | 3] != 129) {
        std::fprintf(stderr, "height x3: %u\\n", heightmap[(2 << 4) | 3]);
        return 13;
    }
    if (heightmap[(2 << 4) | 4] != 201) {
        std::fprintf(stderr, "height x4: %u\\n", heightmap[(2 << 4) | 4]);
        return 14;
    }
    if (heightmap[0] != 0) {
        std::fprintf(stderr, "empty height: %u\\n", heightmap[0]);
        return 15;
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

    return EXIT_SUCCESS;
}
