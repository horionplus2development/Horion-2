#include "HoleBuilder.h"
#include <Actor/LocalPlayer.h>
#include <Block/BlockPlacer.h>
#include <Game/GameMode.h>
#include <Network/PlayerPackets.h>
#include <algorithm>

bool HoleBuilder::contains(const std::vector<BlockPos>& positions, const BlockPos& wanted) {
    return std::find(positions.begin(), positions.end(), wanted) != positions.end();
}

bool HoleBuilder::isTouching(const BlockPos& position, const BoundingBox& box) { return box.intersects({ position.toVec3(), position.offset(1, 1, 1).toVec3() }); }

bool HoleBuilder::stopsBlocks(const Actor* actor) { return actor->isEnderCrystal() || actor->isPlayer() || actor->isMob(); }

std::optional<BoundingBox> HoleBuilder::findObstacle(const LocalPlayer* player, const Actor* actor) {
    const Vec3 position = actor->getPosition();
    if (position.distanceTo(player->getPosition()) > ObstacleRange) return std::nullopt;
    if (actor->isEnderCrystal()) {
        const float half = CrystalSize * 0.5f;
        return BoundingBox{ position - Vec3{ half, 0.0f, half }, position + Vec3{ half, CrystalSize, half } };
    }
    return stopsBlocks(actor) ? actor->getBoundingBox() : std::nullopt;
}

std::vector<BlockPos> HoleBuilder::findFootprint(BlockSource* region, const BoundingBox& box) {
    const Vec3 center = box.center();
    const float layer = box.lower.y + LayerTolerance;
    const BlockPos first = BlockPos::containing({ center.x - HalfWidth, layer, center.z - HalfWidth });
    const BlockPos last = BlockPos::containing({ center.x + HalfWidth, layer, center.z + HalfWidth });
    std::vector<BlockPos> footprint{ BlockPos::containing({ center.x, layer, center.z }) };
    for (int x = first.x; x <= last.x; ++x) {
        for (int z = first.z; z <= last.z; ++z) {
            const BlockPos cell{ x, first.y, z };
            if (!contains(footprint, cell) && BlockPlacer::isOpen(region, cell)) footprint.push_back(cell);
        }
    }
    return footprint;
}

std::vector<BlockPos> HoleBuilder::findCells(const std::vector<BlockPos>& footprint) {
    std::vector<BlockPos> cells;
    for (const BlockPos& stood : footprint) cells.push_back(stood.offset(0, -1, 0));
    for (const BlockPos& stood : footprint) {
        for (const BlockPos& side : Sides) {
            const BlockPos cell = stood.offset(side.x, side.y, side.z);
            if (!contains(footprint, cell) && !contains(cells, cell)) cells.push_back(cell);
        }
    }
    return cells;
}

bool HoleBuilder::placeBlock(LocalPlayer* player, BlockSource* region, const BlockPos& position) {
    GameMode* gameMode = player->getGameMode();
    const std::optional<BlockPlacer::Support> support = BlockPlacer::isOpen(region, position) ? BlockPlacer::findSupport(region, position) : std::nullopt;
    if (!gameMode || !support) return false;
    gameMode->buildBlock(support->position, support->face);
    PlayerPackets::sendPlace(player, support->position, region->getBlock(support->position), support->face, player->getInventory()->getSelectedSlot());
    return true;
}
