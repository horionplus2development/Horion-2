#pragma once

#include <Modules/Module.h>

class Replenish : public Module {
public:
    Replenish();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    static constexpr int PauseTicks = 2;
    static constexpr int LongestPause = 8;
    static constexpr std::string_view BottleName = "glass_bottle";
    static constexpr std::string_view PotionSuffix = "potion";

    struct WantedItem {
        std::string name;
        int variant = 0;
        bool ranOut = false;
    };

    static WantedItem describe(const ItemStack* stack);
    static bool matches(const ItemStack* stack, const WantedItem& wanted);
    static bool isUsedUp(const ItemStack* stack, const WantedItem& wanted);
    static int findRefill(const PlayerInventory& inventory, const WantedItem& wanted, int countToBeat);

    void learn(const PlayerInventory& inventory, int slot, bool isPlaying);
    int findSource(const PlayerInventory& inventory, int slot) const;
    void startRefill(const PlayerInventory& inventory, bool isUsingItem);
    void continueRefill(LocalPlayer* player);
    void stopRefill();

    SliderSetting* threshold;
    SliderSetting* delay;

    std::atomic<bool> restarted = true;
    std::array<WantedItem, PlayerInventory::HotbarSize> wantedItems;
    int ticksUntilRefill = 0;
    int refillSlot = PlayerInventory::NoSlot;
    int lastSlot = 0;
    int lastCount = 0;
    int pausedTicks = 0;
    int steadyTicks = 0;
};
