#pragma once

#include <Modules/Module.h>

class ClickGui : public Module {
public:
    ClickGui();

    void onEnable() override;
    void onKeybind() override;

    float getScale() const { return scale->value; }
    int getFont() const { return font->selected; }

private:
    ModeSetting* font;
    SliderSetting* scale;
};
