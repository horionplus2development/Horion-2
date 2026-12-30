#pragma once

#include <Math/BoundingBox.h>
#include <Math/Vector.h>
#include <optional>
#include <vector>

class Actor;
class BlockSource;
class LocalPlayer;

class HoleBuilder {
public:
    static constexpr const char* BlockName = "obsidian";

    static bool contains(const std::vector<BlockPos>& positions, const BlockPos& wanted);
    static bool isTouching(const BlockPos& position, const BoundingBox& box);
    static bool stopsBlocks(const Actor* actor);
    static std::optional<BoundingBox> findObstacle(const LocalPlayer* player, const Actor* actor);
    static std::vector<BlockPos> findFootprint(BlockSource* region, const BoundingBox& box);
    static std::vector<BlockPos> findCells(const std::vector<BlockPos>& footprint);
    static bool placeBlock(LocalPlayer* player, BlockSource* region, const BlockPos& position);

private:
    static constexpr BlockPos Sides[] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
    static constexpr float ObstacleRange = 6.5f;
    static constexpr float CrystalSize = 2.0f;
    static constexpr float HalfWidth = 0.299f;
    static constexpr float LayerTolerance = 0.2f;
};
