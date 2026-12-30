#pragma once

#include <Modules/Module.h>

class Phase : public Module {
public:
    Phase();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    static constexpr float StandingHeight = 1.8f;
};
