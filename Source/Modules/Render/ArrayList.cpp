#include "ArrayList.h"

ArrayList::ArrayList() : Module("ArrayList", "Displays enabled modules", Category::Render) {
    worksOnLatest = true;
    style = add<ModeSetting>("Mode", std::vector<std::string>{ "Outline", "Full", "Split", "Bar", "Right", "None" });
    bottom = add<ToggleSetting>("Bottom", false);
    modes = add<ToggleSetting>("Modes", true);
    binds = add<ToggleSetting>("Show Keybind", true);
    opacity = add<SliderSetting>("Opacity", 150.0f, 0.0f, 255.0f, 1.0f);
    scale = add<SliderSetting>("Scale", 1.0f, 0.5f, 1.5f, 0.1f);
    spacing = add<SliderSetting>("Spacing", 0.0f, 0.0f, 1.0f, 0.1f);
}

std::string ArrayList::textOf(const Module& module) const {
    std::string text = module.getName();
    const std::string moduleStatus = modes->value ? module.getStatus() : std::string();
    if (!moduleStatus.empty()) text += tagged(moduleStatus);
    if (binds->value && module.getKeybind()) text += tagged(KeyNames::nameOf(module.getKeybind()));
    return text;
}

std::vector<ArrayList::Row> ArrayList::collectRows() {
    std::vector<Row> rows;
    for (const auto& module : ModuleManager::getModules()) {
        if (module->isHidden()) continue;
        Slide& slide = slides[module.get()];
        const bool isShown = module->isEnabled();
        if (!isShown && slide.in == 0.0f && slide.out == 0.0f) continue;
        std::string text = textOf(*module);
        const float width = InterfacePainter::textWidth(text) + SortPadding;
        rows.push_back({ std::move(text), width, isShown, &slide });
    }
    std::sort(rows.begin(), rows.end());
    return rows;
}

float ArrayList::elapsedFrames() {
    const auto now = std::chrono::steady_clock::now();
    const float seconds = std::chrono::duration<float>(now - lastFrame).count();
    lastFrame = now;
    return std::clamp(seconds * AnimationFrameRate, 0.0f, LongestStep);
}

void ArrayList::drawRow(const Area& row, const Area& underline, const std::string& text, bool first, bool enabled, const Color& color) const {
    const bool inverted = bottom->value;
    const Color shade{ 0.0f, 0.0f, 0.0f, opacity->value / 255.0f };
    const Area leftLine{ row.left - 1.0f, row.top, row.left, row.bottom };
    Area rightLine{ row.right - 1.0f, row.top, row.right, row.bottom };
    fill(row, shade);
    switch (style->selected.load()) {
    case Outline:
        fill(leftLine, color);
        if (enabled) fill(underline, color);
        break;
    case Full:
        fill(leftLine, color);
        if (enabled) fill(underline, color);
        if (first)
            fill(inverted ? Area{ row.left, row.bottom - 1.0f, row.right + 1.0f, row.bottom } : Area{ row.left - 1.0f, row.top - 1.0f, row.right, row.top }, color);
        fill(rightLine, color);
        break;
    case Split: fill(leftLine, color); break;
    case Bar: fill(rightLine, color); break;
    case Right:
        if (first) {
            fill(inverted ? Area{ row.left, row.bottom, row.right, row.bottom + 2.0f } : Area{ row.left, row.top - 2.0f, row.right, row.top }, shade);
            fill(inverted ? Area{ row.left, row.bottom + 2.0f, row.right, row.bottom + 3.0f } : Area{ row.left, row.top - 3.0f, row.right, row.top - 2.0f }, color);
        }
        (inverted ? rightLine.bottom : rightLine.top) += inverted ? 2.0f : -2.0f;
        fill(rightLine, color);
        break;
    }
    Vec2 corner{ row.left + 4.0f, style->selected == Full ? row.top + 1.0f : row.top };
    if (inverted) corner = { row.left + 3.5f, row.top + 2.0f };
    InterfacePainter::text(corner, text, color, scale->value);
}

void ArrayList::onRenderInterface(void*) {
    if (!InterfacePainter::isReady() || !Interface::isPlaying() || Interface::hidesOtherHud()) return;
    const auto* palette = ModuleManager::get<Interface>();
    const Vec2 screen = InterfacePainter::screenSize();
    const float frames = elapsedFrames();
    const float size = scale->value;
    const float padding = spacing->value * size * 2.0f;
    const float textHeight = InterfacePainter::LineHeight * size;
    const float rowHeight = textHeight + padding;
    const float direction = bottom->value ? -1.0f : 1.0f;
    const bool isWide = style->selected == Full || style->selected == Bar || style->selected == Right;
    float y = bottom->value ? screen.y - textHeight : 0.0f;
    float lastWidth = 0.0f;
    int index = 0;
    Area ending{};
    for (const Row& row : collectRows()) {
        ++index;
        Slide& slide = *row.slide;
        const float width = InterfacePainter::textWidth(row.text, size) + (isWide ? 4.0f : 2.0f);
        float x = std::max(screen.x - slide.in, screen.x - width - padding);
        slide.in += (padding + width - slide.in) * (1.0f - std::pow(1.0f - SlideInAmount, frames));
        if (row.enabled) {
            slide.out = 0.0f;
        } else {
            x += slide.out;
            slide.out += SlideOutSpeed * frames;
            y -= direction * slide.out / (textHeight + padding * 0.1f);
            if (x > screen.x) slide = {};
        }
        const Area area{ x - 3.0f, y, screen.x + padding, y + rowHeight };
        const float lineY = bottom->value ? area.bottom - 1.0f : area.top;
        const Area underline{ screen.x - (lastWidth + 4.0f + padding), lineY, area.left - 1.0f, lineY + 1.0f };
        drawRow(area, underline, row.text, index == 1, row.enabled, palette->colorAt(-index * palette->getSeparation()));
        ending = bottom->value ? Area{ area.left, area.top, screen.x, area.top + 1.0f } : Area{ area.left - 1.0f, area.bottom, screen.x, area.bottom + 1.0f };
        y += direction * rowHeight;
        lastWidth = width;
    }
    if (index > 0 && (style->selected == Outline || style->selected == Full)) fill(ending, palette->colorAt(-(index + 1) * palette->getSeparation()));
}
