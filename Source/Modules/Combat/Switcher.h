#pragma once

#include <Modules/Module.h>

class Switcher : public Module {
public:
    Switcher();

    void onEnable() override;
    void onDisable() override;
    void onPriorityTick(LocalPlayer* player) override;

    int getSlot(LocalPlayer* player) const;

private:
    static bool hasItem(const PlayerInventory& inventory, int slot);

    int findNext(const PlayerInventory& inventory) const;

    SliderSetting* items;
    SliderSetting* delay;

    std::atomic<int> slot = PlayerInventory::NoSlot;
    int ticksUntilSwap = 0;
};
