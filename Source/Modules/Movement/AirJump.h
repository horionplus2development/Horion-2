#pragma once

#include <Modules/Module.h>

class AirJump : public Module {
public:
    AirJump();

    void onTick(LocalPlayer* player) override;

private:
    static constexpr float JumpMotion = 0.42f;

    bool wasJumping = false;
};
