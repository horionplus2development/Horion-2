#pragma once

#include <ImGui/Imgui.h>
#include <algorithm>
#include <cmath>

struct Vec2;

class ScreenScale {
public:
    static float factor();
    static float pixels(float units, float zoom = 1.0f);
    static float pixelsOn(const Vec2& screen, float units);

private:
    static constexpr float ReferenceWidth = 1920.0f;
    static constexpr float ReferenceHeight = 1080.0f;

    static float factorOf(float width, float height);
    static float wholePixels(float size);
};
