#pragma once

#include <Modules/Module.h>

class ClickTp : public Module {
public:
    ClickTp();

    void onEnable() override;
    void onTick(LocalPlayer* player) override;
    void onMousePress(MouseButton button, bool& cancel) override;

private:
    SliderSetting* range;
    std::atomic<bool> sneaking = false;
    std::atomic<bool> requested = false;
};
