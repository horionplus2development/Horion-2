#pragma once

#include <Modules/Module.h>

class Fly : public Module {
public:
    Fly();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

    static bool cancelsSneak();

private:
    static constexpr float DynamicSpeed = 1.0f;
    enum Mode { Creative, Motion };
    static constexpr InputFlag SneakFlags[] = { InputFlag::Sneaking, InputFlag::SneakDown, InputFlag::PersistSneak, InputFlag::StartSneaking };

    static void releaseSneak(LocalPlayer* player);

    void flyLikeCreative(LocalPlayer* player);
    void flyWithMotion(LocalPlayer* player) const;
    void stopCreative(LocalPlayer* player);

    ModeSetting* mode;
    SliderSetting* horizontalSpeed;
    SliderSetting* verticalSpeed;
    SliderSetting* glide;
    ToggleSetting* dynamic;

    std::atomic<bool> wantsToFly = false;
    bool allowedFlying = false;
    std::atomic<bool> stopsSneaking = false;

    static inline const Fly* instance = nullptr;
};
