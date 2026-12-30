#pragma once

#include <Modules/Module.h>

class EntitySpeed : public Module {
public:
    EntitySpeed();

    void onEnable() override;
    void onTick(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

private:
    SliderSetting* speed;
};
