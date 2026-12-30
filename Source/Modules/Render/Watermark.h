#pragma once

#include <Modules/Module.h>

class Watermark : public Module {
public:
    Watermark();

    bool drawsInterface() const override { return true; }
    void onRenderInterface(void* interfaceContext) override;

private:
    static constexpr const char* Name = "Horion";

    SliderSetting* positionX;
    SliderSetting* positionY;
    SliderSetting* scale;
};
