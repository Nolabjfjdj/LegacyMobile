#pragma once

#include "CompressedTileStorage.h"
#include "SparseDataStorage.h"

namespace ChunkSectionStorage {
inline CompressedTileStorage *blocks(
    CompressedTileStorage *lower,
    CompressedTileStorage *upper,
    int y,
    int sectionHeight
) {
    return y >= sectionHeight ? upper : lower;
}

inline SparseDataStorage *data(
    SparseDataStorage *lower,
    SparseDataStorage *upper,
    int y,
    int sectionHeight
) {
    return y >= sectionHeight ? upper : lower;
}

inline int localY(int y, int sectionHeight) {
    return y % sectionHeight;
}
}
