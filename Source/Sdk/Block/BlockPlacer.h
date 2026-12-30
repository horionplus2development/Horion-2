#pragma once

#include "Block.h"
#include "BlockSource.h"
#include <Math/Vector.h>
#include <cstdint>
#include <optional>
#include <string_view>

class GameMode;

class BlockPlacer {
public:
    struct Support {
        BlockPos position;
        uint8_t face;
    };

    static std::optional<Support> findSupport(BlockSource* region, const BlockPos& position);
    static bool isOpen(BlockSource* region, const BlockPos& position);
    static bool hasSupport(BlockSource* region, const BlockPos& position);
    static bool place(GameMode* gameMode, BlockSource* region, const BlockPos& position);

private:
    static constexpr BlockPos FaceDirections[] = { { 0, -1, 0 }, { 0, 1, 0 }, { 0, 0, -1 }, { 0, 0, 1 }, { -1, 0, 0 }, { 1, 0, 0 } };

    static bool opensWhenUsed(const Block* block);
};
