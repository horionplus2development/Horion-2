#pragma once

#include <Modules/Module.h>

class AntiCrystal : public Module {
public:
    AntiCrystal();

    void onUpdate(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

private:
    SliderSetting* depth;
};
