#include "../IOSWorldPreamble.h"
#include "CompressedTileStorage.h"

#include <cstdlib>

int main() {
    CompressedTileStorage::staticCtor();

    CompressedTileStorage storage(true);
    if (storage.get(1, 2, 3) != 0) {
        return EXIT_FAILURE;
    }

    storage.set(1, 2, 3, 7);
    if (storage.get(1, 2, 3) != 7) {
        return EXIT_FAILURE;
    }

    storage.set(2, 2, 3, 11);
    if (storage.get(1, 2, 3) != 7 || storage.get(2, 2, 3) != 11) {
        return EXIT_FAILURE;
    }

    CompressedTileStorage copy(&storage);
    if (!storage.isSameAs(&copy) || copy.get(1, 2, 3) != 7 || copy.get(2, 2, 3) != 11) {
        return EXIT_FAILURE;
    }

    copy.set(1, 2, 3, 19);
    if (copy.get(1, 2, 3) != 19 || storage.get(1, 2, 3) != 7) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
