#pragma once

#include <Modules/Module.h>

class EntityControl : public Module {
public:
    EntityControl();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

private:
    static std::string_view stickFor(const Actor& animal);
    void holdStick(LocalPlayer* player, const Actor* animal);

    ToggleSetting* steerWithoutStick;
    ToggleSetting* fullSpeed;
    std::atomic<bool> riding = false;
    std::atomic<float> yaw = 0.0f;
    std::atomic<int> stickSlot = -1;
};
