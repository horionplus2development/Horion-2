#pragma once

#include <Modules/Module.h>

class PacketMine;

class AutoCity : public Module {
public:
    AutoCity();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;

    std::optional<BlockPos> getCityWall() const { return cityWall; }
    bool hasOpenWall() const { return isWallOpen; }
    void setClearsCovers(bool clears) { clearsCovers = clears; }

private:
    static constexpr uint8_t TopFace = 1;
    static constexpr float LongestRange = 16.0f;
    static constexpr int QuietTicks = 11;
    static constexpr int MostQuietTicks = 40;

    static std::vector<BlockPos> findWalls(BlockSource* region, const BoundingBox& box);
    static bool holdsCrystal(BlockSource* region, const BlockPos& wall);
    static bool isBeside(BlockSource* region, const std::vector<Actor*>& enemies, const BlockPos& wall);

    std::vector<Actor*> findEnemies(LocalPlayer* player) const;
    std::optional<BlockPos> chooseWall(LocalPlayer* player, BlockSource* region, const PacketMine& miner, Actor* enemy) const;
    void holdFire(const PacketMine& miner, const BlockPos& wall);

    ToggleSetting* holdsFire;

    std::optional<BlockPos> cityWall;
    std::optional<BlockPos> minedBlock;
    int quietTicks = 0;
    bool isWallOpen = false;
    bool clearsCovers = false;
    bool startedMiner = false;
};
