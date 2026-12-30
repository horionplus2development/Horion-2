#pragma once

#include <Modules/Module.h>

class Jetpack : public Module {
public:
    Jetpack();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    SliderSetting* horizontalSpeed;
    SliderSetting* verticalSpeed;
    ToggleSetting* hold;
};
