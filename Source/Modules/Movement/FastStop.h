#pragma once

#include <Modules/Module.h>

class FastStop : public Module {
public:
    FastStop();

    void onTick(LocalPlayer* player) override;
};
