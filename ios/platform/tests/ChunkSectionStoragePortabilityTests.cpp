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

    if (ChunkSectionStorage::highestNonEmptyY(&lowerBlocks, &upperBlocks, 128) != 132) {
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

    byteArray blockInput(65536);
    byteArray blockOutput(65536);
    for (unsigned int i = 0; i < blockInput.length; ++i) {
        blockInput[i] = static_cast<unsigned char>((i * 37 + 11) & 0xff);
    }
    ChunkSectionStorage::setSectionData(&lowerBlocks, &upperBlocks, blockInput, 32768);
    ChunkSectionStorage::getSectionData(&lowerBlocks, &upperBlocks, blockOutput, 32768);
    for (unsigned int i = 0; i < blockInput.length; ++i) {
        if (blockInput[i] != blockOutput[i]) {
            return EXIT_FAILURE;
        }
    }

    byteArray dataInput(32768);
    byteArray dataOutput(32768);
    byteArray lightOutput(32768);
    for (unsigned int i = 0; i < dataInput.length; ++i) {
        dataInput[i] = static_cast<unsigned char>((i * 19 + 7) & 0xff);
    }
    ChunkSectionStorage::setSectionData(&lowerData, &upperData, dataInput, 16384);
    ChunkSectionStorage::getSectionData(&lowerData, &upperData, dataOutput, 16384);
    ChunkSectionStorage::setSectionData(&lowerSky, &upperSky, dataInput, 16384);
    ChunkSectionStorage::getSectionData(&lowerSky, &upperSky, lightOutput, 16384);
    for (unsigned int i = 0; i < dataInput.length; ++i) {
        if (dataInput[i] != dataOutput[i] || dataInput[i] != lightOutput[i]) {
            return EXIT_FAILURE;
        }
    }

    delete[] blockInput.data;
    delete[] blockOutput.data;
    delete[] dataInput.data;
    delete[] dataOutput.data;
    delete[] lightOutput.data;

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
