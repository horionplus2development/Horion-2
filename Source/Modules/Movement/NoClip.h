#pragma once

#include <Modules/Module.h>

class NoClip : public Module {
public:
    NoClip();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    static constexpr Ability SpectatorAbilities[] = { Ability::NoClip, Ability::MayFly, Ability::Flying };
    static constexpr float TeleportDistance = 2.0f;

    SliderSetting* horizontalSpeed;
    SliderSetting* verticalSpeed;

    std::atomic<bool> restarted = false;
    std::optional<Vec3> anchor;
    std::vector<Ability> granted;
};
