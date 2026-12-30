#pragma once

#include <Modules/Module.h>

class NoRender : public Module {
public:
    NoRender();

    bool hidesFire() const { return isEnabled() && fire->value; }
    bool hidesParticles() const { return isEnabled() && particles->value; }
    bool hidesMobShadows() const { return isEnabled() && mobShadows->value; }
    bool hidesArmor() const { return isEnabled() && armor->value; }

private:
    ToggleSetting* fire;
    ToggleSetting* particles;
    ToggleSetting* mobShadows;
    ToggleSetting* armor;
};
