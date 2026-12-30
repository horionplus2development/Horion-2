#pragma once

#include <Modules/Module.h>

class BlockReach : public Module {
public:
    BlockReach();

    void onUpdate(LocalPlayer* player) override;
    float extend(float reach) const;

private:
    SliderSetting* distance;
};
