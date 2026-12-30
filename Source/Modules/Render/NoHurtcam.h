#pragma once

#include <Modules/Module.h>

class NoHurtcam : public Module {
public:
    NoHurtcam();

    void onTick(LocalPlayer* player) override;
    void onFrameStart(LocalPlayer* player) override;
};
