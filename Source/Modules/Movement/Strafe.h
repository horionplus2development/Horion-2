#pragma once

#include <Modules/Module.h>

class Strafe : public Module {
public:
    Strafe();

    void onTick(LocalPlayer* player) override;

private:
    static constexpr float JumpVelocity = 0.42f;

    static bool canStrafe(LocalPlayer* player);

    SliderSetting* speed;
    ToggleSetting* autoJump;
};
