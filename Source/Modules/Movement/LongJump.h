#pragma once

#include <Modules/Module.h>

class LongJump : public Module {
public:
    LongJump();

    void onEnable() override;
    void onTick(LocalPlayer* player) override;

private:
    static constexpr int TakeoffTicks = 3;

    SliderSetting* speed;
    SliderSetting* height;
    std::atomic<int> ticksInAir = 0;
};
