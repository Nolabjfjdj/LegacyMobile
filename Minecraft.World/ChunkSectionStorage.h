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

template <typename Storage, typename Array>
inline void setSectionData(Storage *lower, Storage *upper, Array data, unsigned int sectionSize) {
    lower->setData(data, 0);
    if (data.length > sectionSize) {
        upper->setData(data, sectionSize);
    }
}

template <typename Storage, typename Array>
inline void getSectionData(Storage *lower, Storage *upper, Array data, unsigned int sectionSize) {
    lower->getData(data, 0);
    if (data.length > sectionSize) {
        upper->getData(data, sectionSize);
    }
}

template <typename Storage>
inline int highestNonEmptyY(Storage *lower, Storage *upper, int sectionHeight) {
    int highest = -1;
    if (upper) {
        highest = upper->getHighestNonEmptyY() + sectionHeight;
    }
    if (highest < 0) {
        highest = lower->getHighestNonEmptyY();
    }
    if (highest < 0) {
        highest = 0;
    }
    return highest;
}

inline int localY(int y, int sectionHeight) {
    return y % sectionHeight;
}
}
