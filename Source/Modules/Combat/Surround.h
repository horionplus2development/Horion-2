#pragma once

#include <Modules/Module.h>

class Surround : public Module {
public:
    Surround();

    void onEnable() override;
    void onDisable() override;
    void onUpdate(LocalPlayer* player) override;
    void onPriorityTick(LocalPlayer* player) override;

private:
    enum Switch { NoSwitch, NormalSwitch, SilentSwitch };

    static int place(LocalPlayer* player, BlockSource* region, const BlockPos& position);

    BlockSource* findRegion(LocalPlayer* player) const;
    void pauseOthers() const;
    void placeInstantly(LocalPlayer* player, bool resendsMined);
    void resendCells(LocalPlayer* player, BlockSource* region, const std::vector<BlockPos>& cells) const;
    void clearBlockedCells(LocalPlayer* player, std::vector<BlockPos>& cells) const;
    bool placeCells(LocalPlayer* player, BlockSource* region, const std::vector<BlockPos>& cells);

    ToggleSetting* instant;
    SliderSetting* placeDelay;
    SliderSetting* blocksPerTick;
    ModeSetting* switchMode;
    ToggleSetting* breakCrystals;
    ToggleSetting* jumpDisable;
    ToggleSetting* stopOnEat;
    ToggleSetting* stopOnPlace;

    int ticksUntilPlace = 0;
    bool isPlacing = false;
    std::vector<BlockPos> sentCells;
};
