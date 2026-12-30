#pragma once

#include <Modules/Module.h>

class Glide : public Module {
public:
    Glide();

    void onTick(LocalPlayer* player) override;

private:
    SliderSetting* upSpeed;
    SliderSetting* downSpeed;
    SliderSetting* fallSpeed;
};
