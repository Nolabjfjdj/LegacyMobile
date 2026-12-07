#include "../IOSWorldPreamble.h"
#include "SparseDataStorage.h"
#include "SparseLightStorage.h"

#include <cstdlib>

int main() {
    SparseDataStorage::staticCtor();
    SparseLightStorage::staticCtor();

    {
        SparseDataStorage blocks;
        if (blocks.get(1, 2, 3) != 0) {
            return EXIT_FAILURE;
        }

        blocks.set(1, 2, 3, 7);
        blocks.set(4, 5, 6, 11);
        if (blocks.get(1, 2, 3) != 7 || blocks.get(4, 5, 6) != 11) {
            return EXIT_FAILURE;
        }

        SparseDataStorage blockCopy(&blocks);
        blockCopy.set(1, 2, 3, 13);
        if (blockCopy.get(1, 2, 3) != 13 || blocks.get(1, 2, 3) != 7) {
            return EXIT_FAILURE;
        }

        for (int i = 0; i < 3; ++i) {
            SparseDataStorage::tick();
        }
    }

    {
        SparseLightStorage light(true);
        if (light.get(1, 127, 3) != 15 || light.get(1, 126, 3) != 0) {
            return EXIT_FAILURE;
        }

        light.set(1, 127, 3, 7);
        if (light.get(1, 127, 3) != 7) {
            return EXIT_FAILURE;
        }

        SparseLightStorage lightCopy(&light);
        lightCopy.setAllBright();
        if (lightCopy.get(1, 127, 3) != 15 || light.get(1, 127, 3) != 7) {
            return EXIT_FAILURE;
        }

        for (int i = 0; i < 3; ++i) {
            SparseLightStorage::tick();
        }
    }

    return EXIT_SUCCESS;
}
