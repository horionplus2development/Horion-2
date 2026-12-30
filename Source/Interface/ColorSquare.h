#pragma once

#include "Pointer.h"
#include <Settings/ColorSetting.h>
#include <algorithm>
#include <cmath>

class ColorSquare {
public:
    static float height(float width);

    void draw(const Painter& painter, const Box& area, ColorSetting& setting, const Pointer& pointer);

private:
    static constexpr int HueSteps = 6;
    static constexpr float BarUnits = 10.0f;
    static constexpr float GapUnits = 5.0f;
    static constexpr float MarkerUnits = 3.0f;

    struct Layout {
        Box square;
        Box hue;
        Box opacity;
    };

    static Layout layoutFor(const Box& area);
    static float fractionBetween(float start, float end, float position);
    static void drawSquare(ImDrawList* drawList, const Box& square, float hue);
    static void drawSquareMarker(ImDrawList* drawList, const Box& square, float saturation, float brightness);
    static void drawBarMarker(ImDrawList* drawList, const Box& bar, float amount);
    static void drawHueBar(ImDrawList* drawList, const Box& bar, float hue);
    static void drawOpacityBar(ImDrawList* drawList, const Box& bar, Color color);

    enum class Part { None, Square, Hue, Opacity };

    Part held = Part::None;
    const ColorSetting* heldSetting = nullptr;
};
