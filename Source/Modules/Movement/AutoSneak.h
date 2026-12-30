#pragma once

#include <Modules/Module.h>

class AutoSneak : public Module {
public:
    AutoSneak();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

    static bool isSilent() { return instance && instance->isEnabled() && instance->mode->selected == Silent; }

private:
    enum Mode { Silent, Normal };
    static constexpr int RepeatTicks = 20;

    static void holdSneak(LocalPlayer* player, bool held);

    ModeSetting* mode;
    std::atomic<bool> holding = false;
    std::atomic<int> ticksUntilStart = 0;

    static inline const AutoSneak* instance = nullptr;
};
