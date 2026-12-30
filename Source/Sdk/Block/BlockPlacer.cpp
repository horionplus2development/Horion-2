#include "BlockPlacer.h"
#include <Game/GameMode.h>

bool BlockPlacer::opensWhenUsed(const Block* block) {
    const std::string_view name = block->getName();
    return name.find("chest") != std::string_view::npos || name.find("shulker_box") != std::string_view::npos || name == "barrel" || name == "lever" ||
        name.ends_with("_button");
}

std::optional<BlockPlacer::Support> BlockPlacer::findSupport(BlockSource* region, const BlockPos& position) {
    uint8_t face = 0;
    for (const BlockPos& direction : FaceDirections) {
        const BlockPos neighbor = position.offset(-direction.x, -direction.y, -direction.z);
        const Block* block = region->getBlock(neighbor);
        if (block && !block->isReplaceable() && !opensWhenUsed(block)) return Support{ neighbor, face };
        ++face;
    }
    return std::nullopt;
}

bool BlockPlacer::isOpen(BlockSource* region, const BlockPos& position) {
    const Block* block = region->getBlock(position);
    return !block || block->isReplaceable();
}

bool BlockPlacer::hasSupport(BlockSource* region, const BlockPos& position) { return findSupport(region, position).has_value(); }

bool BlockPlacer::place(GameMode* gameMode, BlockSource* region, const BlockPos& position) {
    if (!gameMode || !isOpen(region, position)) return false;
    const std::optional<Support> support = findSupport(region, position);
    if (!support) return false;
    gameMode->buildBlock(support->position, support->face);
    return true;
}
