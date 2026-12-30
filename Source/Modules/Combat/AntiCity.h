#pragma once

#include <Modules/Module.h>

class AntiCity : public Module {
public:
    AntiCity();

    void onDisable() override;
    void onPriorityTick(LocalPlayer* player) override;

private:
    enum Switch { NoSwitch, NormalSwitch, SilentSwitch };
    static constexpr BlockPos Directions[] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 0, 1, 0 }, { 0, -1, 0 } };

    static std::vector<BlockPos> findCovers(BlockSource* region, const BoundingBox& box);
    static void clearBlockedCovers(LocalPlayer* player, std::vector<BlockPos>& covers);

    ModeSetting* switchMode;
};
