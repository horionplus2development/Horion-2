#pragma once

#include "Mojangles.h"
#include <ImGui/Imgui.h>
#include <ImGui/Imgui_internal.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <vector>

class PixelFont {
public:
    static ImFont* add(const char* name, float size);

private:
    using Glyph = Mojangles::Glyph;
    static constexpr int LineCells = Mojangles::Ascent + Mojangles::Descent;
    static constexpr int LetterGap = 1;
    static constexpr float SmallestReadableSize = 8.0f;

    struct Grid {
        float cellSize;
        int stroke;

        explicit Grid(float textSize) : cellSize(cellSizeFor(textSize)), stroke(std::max(1, at(1))) {}
        int at(int cell) const { return static_cast<int>(std::floor(static_cast<float>(cell) * cellSize + 0.5f)); }
        int start(int cell) const { return at(cell); }
        int end(int cell) const { return at(cell) + stroke; }
    };

    static float cellSizeFor(float textSize);
    static bool isLit(const Glyph& glyph, int column, int row);
    static bool touchesOnlyAtCorner(const Glyph& glyph, int column, int row, int stepX, int stepY);
    static int rightEdge(const Glyph& glyph, const Grid& grid, int column, int row);
    static int topEdge(const Glyph& glyph, const Grid& grid, int column, int row);
    static std::vector<unsigned char> rasterize(const Glyph& glyph, const Grid& grid, int width, int height);
    static int findGlyph(ImFontAtlas*, ImFontConfig*, ImWchar codepoint);
    static float densityOf(const ImFontConfig* source, const ImFontBaked* baked);
    static bool setLineMetrics(ImFontAtlas*, ImFontConfig* source, ImFontBaked* baked, void*);
    static bool loadGlyph(ImFontAtlas* atlas, ImFontConfig* source, ImFontBaked* baked, void*, int glyphIndex, ImFontGlyph* loaded, float* advance);
    static const ImFontLoader* pixelLoader();
};
