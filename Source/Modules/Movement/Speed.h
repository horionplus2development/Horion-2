#pragma once

#include <Modules/Module.h>

class Speed : public Module {
public:
    Speed();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    SliderSetting* multiplier;
    float normalSpeed = 0.0f;
    float changedSpeed = -1.0f;
};
