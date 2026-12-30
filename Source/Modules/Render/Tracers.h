#pragma once

#include <Modules/Module.h>

class Tracers : public Module {
public:
    Tracers();

    void onDisable() override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;

private:
    ToggleSetting* mobs;
    ColorSetting* playerColor;
    ColorSetting* friendColor;
    ColorSetting* mobColor;
    SliderSetting* thickness;

    Shared<std::vector<EntityView>> entities;
};
