#include "PixelFont.h"

float PixelFont::cellSizeFor(float textSize) {
    const float cellSize = textSize / static_cast<float>(LineCells);
    return textSize >= SmallestReadableSize ? std::max(cellSize, 1.0f) : cellSize;
}

bool PixelFont::isLit(const Glyph& glyph, int column, int row) {
    const int index = row - glyph.bottom;
    if (index < 0 || index >= glyph.rowCount || column < 0 || column >= glyph.width) return false;
    return (Mojangles::Rows[glyph.firstRow + index] >> column & 1) != 0;
}

bool PixelFont::touchesOnlyAtCorner(const Glyph& glyph, int column, int row, int stepX, int stepY) {
    return isLit(glyph, column + stepX, row + stepY) && !isLit(glyph, column + stepX, row) && !isLit(glyph, column, row + stepY);
}

int PixelFont::rightEdge(const Glyph& glyph, const Grid& grid, int column, int row) {
    const bool joins = isLit(glyph, column + 1, row) || touchesOnlyAtCorner(glyph, column, row, 1, 1) || touchesOnlyAtCorner(glyph, column, row, 1, -1);
    return joins ? std::max(grid.end(column), grid.start(column + 1)) : grid.end(column);
}

int PixelFont::topEdge(const Glyph& glyph, const Grid& grid, int column, int row) {
    const bool joins = isLit(glyph, column, row + 1) || touchesOnlyAtCorner(glyph, column, row, 1, 1) || touchesOnlyAtCorner(glyph, column, row, -1, 1);
    return joins ? std::max(grid.end(row), grid.start(row + 1)) : grid.end(row);
}

std::vector<unsigned char> PixelFont::rasterize(const Glyph& glyph, const Grid& grid, int width, int height) {
    std::vector<unsigned char> pixels(static_cast<size_t>(width) * height, 0);
    const int top = grid.end(glyph.bottom + glyph.rowCount - 1);
    for (int row = glyph.bottom; row < glyph.bottom + glyph.rowCount; ++row) {
        for (int column = 0; column < glyph.width; ++column) {
            if (!isLit(glyph, column, row)) continue;
            const int left = grid.start(column);
            const int right = std::min(rightEdge(glyph, grid, column, row), width);
            const int lastLine = std::min(top - grid.start(row), height);
            for (int line = top - topEdge(glyph, grid, column, row); line < lastLine; ++line)
                std::fill(pixels.begin() + static_cast<ptrdiff_t>(line) * width + left, pixels.begin() + static_cast<ptrdiff_t>(line) * width + right,
                    static_cast<unsigned char>(255));
        }
    }
    return pixels;
}

int PixelFont::findGlyph(ImFontAtlas*, ImFontConfig*, ImWchar codepoint) {
    const Glyph* match = std::lower_bound(
        std::begin(Mojangles::Glyphs), std::end(Mojangles::Glyphs), codepoint, [](const Glyph& glyph, ImWchar wanted) { return glyph.codepoint < wanted; });
    return match != std::end(Mojangles::Glyphs) && match->codepoint == codepoint ? static_cast<int>(match - Mojangles::Glyphs) + 1 : 0;
}

float PixelFont::densityOf(const ImFontConfig* source, const ImFontBaked* baked) { return source->RasterizerDensity * baked->RasterizerDensity; }

bool PixelFont::setLineMetrics(ImFontAtlas*, ImFontConfig* source, ImFontBaked* baked, void*) {
    const float density = densityOf(source, baked);
    const Grid grid(baked->Size * density);
    baked->Ascent = static_cast<float>(grid.at(Mojangles::Ascent)) / density;
    baked->Descent = static_cast<float>(-grid.at(Mojangles::Descent)) / density;
    return true;
}

bool PixelFont::loadGlyph(ImFontAtlas* atlas, ImFontConfig* source, ImFontBaked* baked, void*, int glyphIndex, ImFontGlyph* loaded, float* advance) {
    const Glyph& glyph = Mojangles::Glyphs[glyphIndex - 1];
    const float density = densityOf(source, baked);
    const Grid grid(baked->Size * density);
    const float glyphAdvance = static_cast<float>(grid.at(glyph.width + LetterGap)) / density;
    if (advance) {
        *advance = glyphAdvance;
        return true;
    }
    loaded->AdvanceX = glyphAdvance;
    if (glyph.rowCount == 0) return true;
    const int width = grid.end(glyph.width - 1);
    const int top = grid.end(glyph.bottom + glyph.rowCount - 1);
    const int height = top - grid.start(glyph.bottom);
    const ImFontAtlasRectId packed = ImFontAtlasPackAddRect(atlas, width, height);
    if (packed == ImFontAtlasRectId_Invalid) return false;
    const std::vector<unsigned char> pixels = rasterize(glyph, grid, width, height);
    const float topLine = std::round(baked->Ascent) - static_cast<float>(top) / density;
    loaded->X0 = 0.0f;
    loaded->Y0 = topLine;
    loaded->X1 = static_cast<float>(width) / density;
    loaded->Y1 = topLine + static_cast<float>(height) / density;
    loaded->Visible = true;
    loaded->PackId = packed;
    ImFontAtlasBakedSetFontGlyphBitmap(atlas, baked, source, loaded, ImFontAtlasPackGetRect(atlas, packed), pixels.data(), ImTextureFormat_Alpha8, width);
    return true;
}

const ImFontLoader* PixelFont::pixelLoader() {
    static const ImFontLoader loader = [] {
        ImFontLoader created;
        created.Name = "PixelFont";
        created.FontSrcGetGlyphIndexFromCodepoint = findGlyph;
        created.FontBakedInit = setLineMetrics;
        created.FontBakedLoadGlyph = loadGlyph;
        return created;
    }();
    return &loader;
}

ImFont* PixelFont::add(const char* name, float size) {
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.FontLoader = pixelLoader();
    config.SizePixels = size;
    config.OversampleH = 1;
    config.OversampleV = 1;
    config.PixelSnapH = true;
    std::snprintf(config.Name, sizeof(config.Name), "%s", name);
    return ImGui::GetIO().Fonts->AddFont(&config);
}
