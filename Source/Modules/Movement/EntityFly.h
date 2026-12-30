#pragma once

#include <Modules/Module.h>

class EntityFly : public Module {
public:
    EntityFly();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

    static bool isFlying() { return instance && instance->isEnabled() && instance->flying; }

private:
    static constexpr float LargestDrift = 1.5f;
    static constexpr float FastestCorrection = 0.3f;

    SliderSetting* horizontalSpeed;
    SliderSetting* verticalSpeed;
    SliderSetting* catchUpSteps;
    std::atomic<bool> flying = false;
    float height = 0.0f;

    static inline const EntityFly* instance = nullptr;
};
