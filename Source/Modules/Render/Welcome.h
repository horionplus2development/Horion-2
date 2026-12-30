#pragma once

#include <Modules/Module.h>

class Welcome : public Module {
public:
    Welcome();

    bool drawsInterface() const override { return true; }
    void onUpdate(LocalPlayer* player) override;
    void onRenderInterface(void* interfaceContext) override;

private:
    enum TextMode { Slime, WelcomeText, XinChao, Ditmemay };

    std::string greeting() const;

    ModeSetting* textMode;
    SliderSetting* positionX;
    SliderSetting* positionY;
    SliderSetting* scale;

    Shared<std::string> playerName;
};
