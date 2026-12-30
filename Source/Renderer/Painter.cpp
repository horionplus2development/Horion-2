#include "Painter.h"
#include <Fonts/FontLibrary.h>
#include <Misc/NameSpoofer.h>
#include <Settings/ColorSetting.h>

Painter::Painter(ImDrawList* drawList, float textSize)
    : drawList(drawList), font(FontLibrary::selected()), size(textSize), shadowOffset(std::max(1.0f, std::round(textSize * ShadowPerTextSize))) {}

float Painter::stretchedSizeFor(float height) {
    const auto match = std::lower_bound(std::begin(StretchedSizes), std::end(StretchedSizes), height);
    return match == std::end(StretchedSizes) ? *std::prev(match) : *match;
}

void Painter::addStretchedText(ImDrawList* drawList, ImFont* font, ImVec2 position, float height, ImU32 color, const std::string& text) {
    const ImVec4 everywhere(-FLT_MAX, -FLT_MAX, FLT_MAX, FLT_MAX);
    const float bakedSize = stretchedSizeFor(height);
    const float stretch = height / bakedSize;
    const int firstVertex = drawList->VtxBuffer.Size;
    font->RenderText(drawList, bakedSize, ImVec2(0.0f, 0.0f), color, everywhere, text.data(), text.data() + text.size());
    for (int index = firstVertex; index < drawList->VtxBuffer.Size; ++index) {
        ImVec2& vertex = drawList->VtxBuffer[index].pos;
        vertex = ImVec2(position.x + vertex.x * stretch, position.y + vertex.y * stretch);
    }
}

ImU32 Painter::pack(const Color& color) { return ImGui::ColorConvertFloat4ToU32(ImVec4(color.red, color.green, color.blue, color.alpha)); }

ImU32 Painter::shadowOf(ImU32 color) { return (color & IM_COL32_A_MASK) | (color >> 2 & 0x003F3F3F); }

void Painter::fill(const Box& box, ImU32 color) const { drawList->AddRectFilled(box.min, box.max, color); }

void Painter::text(ImVec2 position, ImU32 color, const std::string& text) const {
    const std::string shown = NameSpoofer::spoof(text).value_or(text);
    const char* begin = shown.data();
    const char* end = begin + shown.size();
    drawList->AddText(font, size, ImVec2(position.x + shadowOffset, position.y + shadowOffset), shadowOf(color), begin, end);
    drawList->AddText(font, size, position, color, begin, end);
}

void Painter::stretchedText(ImVec2 position, float height, ImU32 color, const std::string& text, bool hasShadow) const {
    if (text.empty() || height <= 0.0f) return;
    const std::string shown = NameSpoofer::spoof(text).value_or(text);
    const ImVec2 corner(std::round(position.x), std::round(position.y));
    const float shadow = std::max(1.0f, std::round(height * ShadowPerTextSize));
    if (hasShadow) addStretchedText(drawList, font, ImVec2(corner.x + shadow, corner.y + shadow), height, shadowOf(color), shown);
    addStretchedText(drawList, font, corner, height, color, shown);
}

float Painter::measure(const std::string& text, float height) const {
    const std::string shown = NameSpoofer::spoof(text).value_or(text);
    return font->CalcTextSizeA(height, FLT_MAX, 0.0f, shown.data(), shown.data() + shown.size()).x;
}

float Painter::textWidth(const std::string& text, float height) const {
    const float bakedSize = stretchedSizeFor(height);
    return measure(text, bakedSize) * height / bakedSize;
}

float Painter::textWidth(const std::string& text) const { return std::ceil(measure(text, size)); }
