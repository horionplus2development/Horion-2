#pragma once

#include <Modules/Module.h>

class AntiPistonCrystal : public Module {
public:
    AntiPistonCrystal();

    void onDisable() override;
    void onUpdate(LocalPlayer* player) override;
    void onPriorityTick(LocalPlayer* player) override;

private:
    enum Switch { NoSwitch, NormalSwitch, SilentSwitch };
    static constexpr BlockPos PushDirections[] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
    static constexpr BlockPos Neighbors[] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 0, 1, 0 }, { 0, -1, 0 } };
    static constexpr std::string_view PowerBlocks[] = { "redstone_block", "redstone_torch", "unlit_redstone_torch", "redstone_wire", "lever", "observer" };
    static constexpr float BlockRange = 6.0f;
    static constexpr float FeetTolerance = 0.2f;
    static constexpr int CrystalRange = 2;
    static constexpr int LowestCrystal = -1;
    static constexpr int HighestCrystal = 3;
    static constexpr int LongestPush = 2;

    static BlockSource* findRegion(LocalPlayer* player);
    static bool isPiston(BlockSource* region, const BlockPos& position);
    static bool isPower(BlockSource* region, const BlockPos& position);
    static int distanceSquared(const BlockPos& first, const BlockPos& second);

    void findAttacks(BlockSource* region, const std::vector<Actor*>& actors, const BlockPos& feet);
    void findPistons(BlockSource* region, const BlockPos& crystal, const BlockPos& feet);
    void findPower(BlockSource* region);
    void remember(const BlockPos& cell);
    void clearObstacles(LocalPlayer* player, const std::vector<Actor*>& actors, std::vector<BlockPos>& cells) const;
    void placeCells(LocalPlayer* player, BlockSource* region, const std::vector<BlockPos>& cells) const;
    void resendMined(LocalPlayer* player, BlockSource* region) const;

    ModeSetting* switchMode;
    ToggleSetting* breakCrystals;

    std::vector<BlockPos> blockedCells;
    std::vector<BlockPos> sentCells;
};
