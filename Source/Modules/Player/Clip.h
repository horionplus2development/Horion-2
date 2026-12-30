#pragma once

#include <Modules/Module.h>

class Clip : public Module {
public:
    Clip();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    static constexpr float FullWidth = 0.6f;

    static void setWidth(LocalPlayer* player, float width);

    SliderSetting* amount;
};
