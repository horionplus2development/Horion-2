#pragma once

#include <Modules/Module.h>

class HighJump : public Module {
public:
    HighJump();

    void onTick(LocalPlayer* player) override;

private:
    static constexpr float Gravity = 0.08f;
    static constexpr float Drag = 0.98f;
    static constexpr float JumpMotion = 0.42f;
    static constexpr float SmallestJump = 0.2f;
    static constexpr float FastestMotion = 10.0f;
    static constexpr int SearchSteps = 24;

    static float heightReachedWith(float motion);
    static float motionFor(float height);

    SliderSetting* height;
    bool wasOnGround = false;
};
