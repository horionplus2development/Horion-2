#pragma once

#include <ImGui/Imgui.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <iterator>
#include <string>

struct Color;

struct Box {
    ImVec2 min;
    ImVec2 max;

    float width() const { return max.x - min.x; }
    float height() const { return max.y - min.y; }
    bool contains(ImVec2 point) const { return point.x >= min.x && point.x < max.x && point.y >= min.y && point.y < max.y; }
};

class Painter {
public:
    Painter(ImDrawList* drawList, float textSize);

    static ImU32 pack(const Color& color);
    static ImU32 shadowOf(ImU32 color);

    void fill(const Box& box, ImU32 color) const;
    void text(ImVec2 position, ImU32 color, const std::string& text) const;
    void stretchedText(ImVec2 position, float height, ImU32 color, const std::string& text, bool hasShadow = true) const;
    float textWidth(const std::string& text) const;
    float textWidth(const std::string& text, float height) const;
    float textSize() const { return size; }
    ImDrawList* list() const { return drawList; }

private:
    static constexpr float ShadowPerTextSize = 1.0f / 11.0f;
    static constexpr float StretchedSizes[] = { 12.0f, 16.0f, 24.0f, 32.0f, 48.0f, 64.0f, 96.0f };

    static float stretchedSizeFor(float height);
    float measure(const std::string& text, float height) const;
    static void addStretchedText(ImDrawList* drawList, ImFont* font, ImVec2 position, float height, ImU32 color, const std::string& text);

    ImDrawList* drawList;
    ImFont* font;
    float size;
    float shadowOffset;
};
