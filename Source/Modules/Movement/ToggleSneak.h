#pragma once

#include <Modules/Module.h>

class ToggleSneak : public Module {
public:
    ToggleSneak();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    std::atomic<bool> sneaking = false;
    bool wasPressed = false;
};
