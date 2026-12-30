#include "ScreenScale.h"
#include <Math/Vector.h>

float ScreenScale::factorOf(float width, float height) { return std::min(width / ReferenceWidth, height / ReferenceHeight); }
float ScreenScale::wholePixels(float size) { return std::max(1.0f, std::round(size)); }

float ScreenScale::factor() {
    const ImVec2 screen = ImGui::GetIO().DisplaySize;
    return factorOf(screen.x, screen.y);
}

float ScreenScale::pixels(float units, float zoom) { return wholePixels(units * zoom * factor()); }
float ScreenScale::pixelsOn(const Vec2& screen, float units) { return wholePixels(units * factorOf(screen.x, screen.y)); }
