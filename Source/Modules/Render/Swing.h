#pragma once

#include <Modules/Module.h>

class Swing : public Module {
public:
    Swing();

    int changeDuration(int ticks) const;

private:
    static constexpr int ShortestSwing = 2;

    SliderSetting* speed;
};
