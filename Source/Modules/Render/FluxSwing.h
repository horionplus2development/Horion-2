#pragma once

#include <Modules/Module.h>

class FluxSwing : public Module {
public:
    FluxSwing();

    void onEnable() override;
    void onDisable() override;

private:
    bool removeTranslation();
    bool removeLatestTranslation();

    CodePatch swingTranslation;
    CodePatch toolSwingTranslation;
};
