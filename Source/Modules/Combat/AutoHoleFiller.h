#pragma once

#include <Modules/Module.h>

class AutoHoleFiller : public Module {
public:
    AutoHoleFiller();

    void onDisable() override;
    void onUpdate(LocalPlayer* player) override;
    void onPriorityTick(LocalPlayer* player) override;

private:
    enum Switch { SilentSwitch, NormalSwitch };
    static constexpr int ClearBlocks = 3;
    static constexpr float LowestAbove = 0.5f;
    static constexpr float HighestAbove = 5.0f;
    static constexpr float FastestMotion = 3.0f;
    static constexpr float OwnHoleRange = 2.0f;
    static constexpr float FeetTolerance = 0.2f;
    static constexpr BlockPos Sides[] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
    static constexpr std::string_view SafeBlocks[] = { "bedrock", "obsidian", "crying_obsidian", "ender_chest", "netherite_block", "ancient_debris" };

    struct Enemy {
        Vec3 feet;
        Vec3 destination;
    };

    struct Hole {
        BlockPos position;
        float enemyDistance;
        float ownDistance;
    };

    static BlockSource* findRegion(LocalPlayer* player);
    static bool isSafe(BlockSource* region, const BlockPos& position);
    static bool isClear(BlockSource* region, const BlockPos& position);
    static bool isOtherHalf(BlockSource* region, const BlockPos& position, const BlockPos& firstHalf);
    static bool isHole(BlockSource* region, const BlockPos& position, bool allowsDouble);
    static float distanceToPath(const Enemy& enemy, const BlockPos& position);

    bool isInRange(const LocalPlayer* player, const BlockPos& position) const;
    std::vector<Enemy> findEnemies(LocalPlayer* player, const std::vector<Actor*>& actors) const;
    std::vector<Hole> findHoles(LocalPlayer* player, BlockSource* region, const std::vector<Enemy>& enemies, const Vec3& ownFeet) const;
    void keepOwnHole(BlockSource* region, const Vec3& ownFeet, std::vector<Hole>& holes) const;
    void readObstacles(LocalPlayer* player, BlockSource* region, const std::vector<Actor*>& actors);
    void placeTargets(LocalPlayer* player, BlockSource* region);
    void replaceEarly(LocalPlayer* player, BlockSource* region) const;

    SliderSetting* range;
    SliderSetting* enemyRadius;
    SliderSetting* predictTicks;
    SliderSetting* replacePackets;
    ModeSetting* switchMode;
    ToggleSetting* doubleHoles;
    ToggleSetting* keepsOwnHole;
    ToggleSetting* breakCrystals;

    std::vector<BlockPos> targets;
    std::vector<BlockPos> filledCells;
    std::vector<BlockPos> sentCells;
    std::vector<BoundingBox> obstacles;
};
