#pragma once

#include <Modules/Module.h>

class AntiLag : public Module {
public:
    AntiLag();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    static constexpr int TicksPerCheck = 5;

    struct GroundItem {
        uint64_t id;
        float distance;
    };

    SliderSetting* mostItems;

    int ticksUntilCheck = 0;
};
