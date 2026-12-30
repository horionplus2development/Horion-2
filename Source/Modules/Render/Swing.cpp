#include "Swing.h"

Swing::Swing() : Module("Swing", "Changes how fast your arm swings", Category::Render) {
    worksOnLatest = true;
    speed = add<SliderSetting>("Speed", 0.5f, 0.1f, 3.0f, 0.1f);
}

int Swing::changeDuration(int ticks) const { return std::max(ShortestSwing, static_cast<int>(std::lround(static_cast<float>(ticks) / speed->value))); }
