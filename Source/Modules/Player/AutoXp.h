#pragma once

#include <Modules/Module.h>

class AutoXp : public Module {
public:
    AutoXp();

    void onEnable() override;
    void onTick(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

    bool isLookingDown() const { return isEnabled() && looksDown; }

private:
    static constexpr std::string_view BottleName = "experience_bottle";
    static constexpr float StraightDown = 90.0f;
    static constexpr float FullDurability = 100.0f;
    static constexpr int PlacePauseTicks = 2;

    static float lowestDurability(const LocalPlayer* player);

    bool mustWait(LocalPlayer* player);
    void throwBottles(LocalPlayer* player, int slot) const;

    SliderSetting* startBelow;
    SliderSetting* repairTo;
    SliderSetting* bottlesPerTick;
    SliderSetting* delay;
    ToggleSetting* stopOnEat;
    ToggleSetting* stopOnPlace;

    bool isRepairing = false;
    int ticksUntilThrow = 0;
    std::atomic<int> placePause = 0;
    std::atomic<bool> looksDown = false;
    std::atomic<bool> sentDown = false;
};
