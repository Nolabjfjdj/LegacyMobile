#pragma once

#include "CompressedTileStorage.h"
#include "SparseDataStorage.h"

namespace ChunkSectionStorage {
template <typename Storage>
inline Storage *section(
    Storage *lower,
    Storage *upper,
    int y,
    int sectionHeight
) {
    return y >= sectionHeight ? upper : lower;
}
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
