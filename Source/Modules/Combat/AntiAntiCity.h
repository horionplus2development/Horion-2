#pragma once

#include <Modules/Module.h>

class AntiAntiCity : public Module {
public:
    AntiAntiCity();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onBreakSent(LocalPlayer* player, const BlockPos& position) override;

private:
    static constexpr const char* CrystalName = "end_crystal";
    static constexpr uint8_t TopFace = 1;

    static void placeCrystal(LocalPlayer* player, const BlockPos& wall);
    static bool breakCrystal(LocalPlayer* player, const BlockPos& wall);

    bool startedCity = false;
};
