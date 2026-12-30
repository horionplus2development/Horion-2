#include "ColorSquare.h"
#include "Theme.h"

ColorSquare::Layout ColorSquare::layoutFor(const Box& area) {
    const float gap = Theme::pixels(GapUnits);
    const float bar = Theme::pixels(BarUnits);
    const float left = area.min.x + gap;
    const float right = area.max.x - gap;
    const float squareTop = area.min.y + gap;
    const float squareBottom = squareTop + right - left;
    const float hueTop = squareBottom + gap;
    const float opacityTop = hueTop + bar + gap;
    return {
        { ImVec2(left, squareTop), ImVec2(right, squareBottom) },
        { ImVec2(left, hueTop), ImVec2(right, hueTop + bar) },
        { ImVec2(left, opacityTop), ImVec2(right, opacityTop + bar) },
    };
}

float ColorSquare::fractionBetween(float start, float end, float position) { return std::clamp((position - start) / (end - start), 0.0f, 1.0f); }

void ColorSquare::drawSquare(ImDrawList* drawList, const Box& square, float hue) {
    const ImU32 pure = Painter::pack(Color::fromHue(hue));
    const ImU32 clear = Theme::Black & ~IM_COL32_A_MASK;
    drawList->AddRectFilledMultiColor(square.min, square.max, Theme::White, pure, pure, Theme::White);
    drawList->AddRectFilledMultiColor(square.min, square.max, clear, clear, Theme::Black, Theme::Black);
    drawList->AddRect(square.min, square.max, Theme::Black, 0.0f, 0, Theme::pixels(Theme::LineUnits));
}

void ColorSquare::drawSquareMarker(ImDrawList* drawList, const Box& square, float saturation, float brightness) {
    const float half = Theme::pixels(MarkerUnits);
    const float line = Theme::pixels(Theme::LineUnits);
    const ImVec2 center(std::round(square.min.x + square.width() * saturation), std::round(square.max.y - square.height() * brightness));
    drawList->AddRect(ImVec2(center.x - half - line, center.y - half - line), ImVec2(center.x + half + line, center.y + half + line), Theme::Black, 0.0f, 0, line);
    drawList->AddRect(ImVec2(center.x - half, center.y - half), ImVec2(center.x + half, center.y + half), Theme::White, 0.0f, 0, line);
}

void ColorSquare::drawBarMarker(ImDrawList* drawList, const Box& bar, float amount) {
    const float marker = Theme::pixels(MarkerUnits);
    const float x = std::round(bar.min.x + (bar.width() - marker) * amount);
    drawList->AddRectFilled(ImVec2(x, bar.min.y), ImVec2(x + marker, bar.max.y), Theme::White);
}

void ColorSquare::drawHueBar(ImDrawList* drawList, const Box& bar, float hue) {
    const float step = bar.width() / HueSteps;
    for (int index = 0; index < HueSteps; ++index) {
        const ImU32 from = Painter::pack(Color::fromHue(static_cast<float>(index) / HueSteps));
        const ImU32 to = Painter::pack(Color::fromHue(static_cast<float>(index + 1) / HueSteps));
        const float left = bar.min.x + step * index;
        drawList->AddRectFilledMultiColor(ImVec2(left, bar.min.y), ImVec2(left + step, bar.max.y), from, to, to, from);
    }
    drawBarMarker(drawList, bar, hue);
}

void ColorSquare::drawOpacityBar(ImDrawList* drawList, const Box& bar, Color color) {
    const float opacity = color.alpha;
    color.alpha = 1.0f;
    const ImU32 solid = Painter::pack(color);
    drawList->AddRectFilledMultiColor(bar.min, bar.max, Theme::Black, solid, solid, Theme::Black);
    drawBarMarker(drawList, bar, opacity);
}

float ColorSquare::height(float width) {
    const float gap = Theme::pixels(GapUnits);
    return width - gap * 2.0f + Theme::pixels(BarUnits) * 2.0f + gap * 4.0f;
}

void ColorSquare::draw(const Painter& painter, const Box& area, ColorSetting& setting, const Pointer& pointer) {
    const Layout layout = layoutFor(area);
    if (pointer.leftPressed) {
        const Part pressed = pointer.isOver(layout.square) ? Part::Square
            : pointer.isOver(layout.hue)                   ? Part::Hue
            : pointer.isOver(layout.opacity)               ? Part::Opacity
                                                           : Part::None;
        if (pressed != Part::None) {
            held = pressed;
            heldSetting = &setting;
        }
    }
    if (!pointer.leftDown) held = Part::None;
    if (heldSetting == &setting) {
        if (held == Part::Square) {
            setting.saturation = fractionBetween(layout.square.min.x, layout.square.max.x, pointer.position.x);
            setting.brightness = fractionBetween(layout.square.max.y, layout.square.min.y, pointer.position.y);
        } else if (held == Part::Hue)
            setting.hue = fractionBetween(layout.hue.min.x, layout.hue.max.x, pointer.position.x);
        else if (held == Part::Opacity)
            setting.alpha = fractionBetween(layout.opacity.min.x, layout.opacity.max.x, pointer.position.x);
    }
    ImDrawList* drawList = painter.list();
    drawSquare(drawList, layout.square, setting.hue);
    drawSquareMarker(drawList, layout.square, setting.saturation, setting.brightness);
    drawHueBar(drawList, layout.hue, setting.hue);
    drawOpacityBar(drawList, layout.opacity, setting.get());
}
