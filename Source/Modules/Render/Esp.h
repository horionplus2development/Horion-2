#pragma once

#include <Modules/Module.h>

class Esp : public Module {
public:
    Esp();

    void onDisable() override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;
    void onRender() override;

private:
    enum Mode { ThreeDimensional, Flat };

    using DrawBox = void (*)(const Vec3& center, const Vec3& size, const Color& fill, const Color& outline);

    void drawEntities(DrawBox drawBox) const;

    ModeSetting* mode;
    ToggleSetting* mobs;
    ColorSetting* playerColor;
    ColorSetting* friendColor;
    ColorSetting* mobColor;
    SliderSetting* fill;

    Shared<std::vector<EntityView>> entities;
};
