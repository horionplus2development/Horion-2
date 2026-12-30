#pragma once

#include <Modules/Module.h>

class EatBob : public Module {
public:
    EatBob();

    void apply(Matrix4& matrix, float ticksLeft, float duration) const;

private:
    static constexpr float BobStart = 0.2f;
    static constexpr float TicksPerBob = 4.0f;
    static constexpr float RaisePower = 27.0f;

    SliderSetting* bobHeight;
    SliderSetting* bobSpeed;
    SliderSetting* offsetX;
    SliderSetting* offsetY;
    SliderSetting* offsetZ;
    SliderSetting* rotationX;
    SliderSetting* rotationY;
    SliderSetting* rotationZ;
};
