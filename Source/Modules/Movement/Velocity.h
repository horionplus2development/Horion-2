#pragma once

#include <Modules/Module.h>

class Velocity : public Module {
public:
    Velocity();

    void onUpdate(LocalPlayer* player) override;
    void onKnockback(LocalPlayer* player, Vec3& motion) override;

private:
    SliderSetting* horizontal;
    SliderSetting* vertical;
};
