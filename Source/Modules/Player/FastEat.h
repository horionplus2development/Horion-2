#pragma once

#include <Modules/Module.h>

class FastEat : public Module {
public:
    FastEat();

    void onTick(LocalPlayer* player) override;

private:
    SliderSetting* speed;
};
