#include "Watermark.h"

Watermark::Watermark() : Module("Watermark", "Displays the watermark", Category::Render) {
    worksOnLatest = true;
    positionX = add<SliderSetting>("Position X %", 1.0f, 0.0f, 100.0f, 0.5f);
    positionY = add<SliderSetting>("Position Y %", 1.5f, 0.0f, 100.0f, 0.5f);
    scale = add<SliderSetting>("Scale", 1.0f, 0.5f, 3.0f, 0.1f);
}

void Watermark::onRenderInterface(void*) {
    if (!InterfacePainter::isReady() || !Interface::isPlaying() || Interface::hidesOtherHud()) return;
    const Vec2 screen = InterfacePainter::screenSize();
    const Vec2 corner{ screen.x * positionX->value / 100.0f, screen.y * positionY->value / 100.0f };
    InterfacePainter::text(corner, Name, ModuleManager::get<Interface>()->colorAt(1), scale->value);
}
