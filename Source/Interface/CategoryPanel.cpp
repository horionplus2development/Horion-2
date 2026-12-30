#include "CategoryPanel.h"
#include "ClickGuiScreen.h"
#include "Theme.h"
#include <Client/ClickGui.h>
#include <Core/GameThread.h>
#include <Input/KeyNames.h>
#include <Modules/ModuleManager.h>

CategoryPanel::CategoryPanel(Category category, const char* title) : category(category), title(title) {}

template <typename Value> void CategoryPanel::toggleMember(std::set<Value>& members, Value value) {
    if (!members.erase(value)) members.insert(value);
}

void CategoryPanel::centerText(const Painter& painter, const Box& row, float x, ImU32 color, const std::string& text) {
    painter.text(ImVec2(x, std::floor(row.min.y + (row.height() - painter.textSize()) * 0.5f)), color, text);
}

void CategoryPanel::setDefaultPosition(int column) {
    left = (DefaultLeftUnits + static_cast<float>(column) * (Theme::PanelUnits + DefaultGapUnits)) / ReferenceWidth;
    top = DefaultTopUnits / ReferenceHeight;
}

std::string CategoryPanel::serialize() const { return std::format("{:.5f} {:.5f} {}", left.load(), top.load(), collapsed ? 1 : 0); }

void CategoryPanel::deserialize(const std::string& text) {
    float savedLeft = 0.0f;
    float savedTop = 0.0f;
    int savedCollapsed = 0;
    if (std::sscanf(text.c_str(), "%f %f %d", &savedLeft, &savedTop, &savedCollapsed) != 3) return;
    left = std::clamp(savedLeft, 0.0f, 1.0f);
    top = std::clamp(savedTop, 0.0f, 1.0f);
    collapsed = savedCollapsed != 0;
}

void CategoryPanel::release() {
    dragging = false;
    pickerHeld = false;
    heldSlider = nullptr;
}

float CategoryPanel::settingHeight(const Setting& setting) const {
    if (!setting.isVisible()) return 0.0f;
    const float row = Theme::pixels(Theme::RowUnits);
    return expandedColors.contains(&setting) ? row + ColorSquare::height(panelWidth() - Theme::pixels(Theme::IndentUnits)) : row;
}

float CategoryPanel::settingsHeight(const Module& module) const {
    float height = Theme::pixels(Theme::RowUnits);
    for (const auto& setting : module.getSettings()) height += settingHeight(*setting);
    return height;
}

float CategoryPanel::valueWidth(const Painter& painter, const Setting& setting) {
    if (const auto* slider = dynamic_cast<const SliderSetting*>(&setting))
        return std::max(painter.textWidth(slider->textFor(slider->minimum)), painter.textWidth(slider->textFor(slider->maximum)));
    if (dynamic_cast<const ToggleSetting*>(&setting)) return std::max(painter.textWidth("On"), painter.textWidth("Off"));
    if (dynamic_cast<const ColorSetting*>(&setting)) return swatchSide(Theme::pixels(Theme::RowUnits)) * 2.0f;
    if (const auto* text = dynamic_cast<const TextSetting*>(&setting)) return painter.textWidth(typedText(*text));
    float widest = 0.0f;
    if (const auto* mode = dynamic_cast<const ModeSetting*>(&setting)) {
        for (const std::string& name : mode->modes) widest = std::max(widest, painter.textWidth(name));
    }
    return widest;
}

std::string CategoryPanel::keybindText(const Module& module) { return ClickGuiScreen::isCapturing(&module) ? "..." : KeyNames::nameOf(module.getKeybind()); }
std::string CategoryPanel::typedText(const TextSetting& setting) {
    const std::string text = setting.get();
    if (ClickGuiScreen::isTyping(&setting)) return text + "_";
    return text.empty() ? "..." : text;
}

float CategoryPanel::panelWidth() const { return std::max(Theme::pixels(Theme::PanelUnits), settingsWidth); }

float CategoryPanel::findSettingsWidth(const Painter& painter) const {
    if (collapsed) return 0.0f;
    float widest = 0.0f;
    for (const auto& module : ModuleManager::getModules()) {
        if (!shows(*module) || !expandedModules.contains(module.get())) continue;
        widest = std::max(widest, painter.textWidth("Bind") + painter.textWidth(keybindText(*module)));
        for (const auto& setting : module->getSettings()) {
            if (setting->isVisible()) widest = std::max(widest, painter.textWidth(setting->getName()) + valueWidth(painter, *setting));
        }
    }
    return widest > 0.0f ? std::ceil(widest + Theme::pixels(Theme::IndentUnits) + Theme::pixels(Theme::PaddingUnits) * 4.0f) : 0.0f;
}

float CategoryPanel::contentHeight() const {
    if (collapsed) return 0.0f;
    float height = 0.0f;
    for (const auto& module : ModuleManager::getModules()) {
        if (!shows(*module)) continue;
        height += Theme::pixels(Theme::RowUnits);
        if (expandedModules.contains(module.get())) height += settingsHeight(*module);
    }
    return height;
}

Box CategoryPanel::bounds() const {
    const ImVec2 screen = ImGui::GetIO().DisplaySize;
    const float width = panelWidth();
    const float header = Theme::pixels(Theme::RowUnits) + Theme::pixels(Theme::LineUnits);
    const float x = std::round(std::clamp(left * screen.x, 0.0f, std::max(0.0f, screen.x - width)));
    const float y = std::round(std::clamp(top * screen.y, 0.0f, std::max(0.0f, screen.y - header)));
    const float height = std::min(header + contentHeight(), screen.y - y);
    return { ImVec2(x, y), ImVec2(x + width, y + height) };
}

Box CategoryPanel::nextRow(float height, float indent) {
    const Box panel = bounds();
    const Box row{ ImVec2(panel.min.x + indent, cursorY), ImVec2(panel.max.x, cursorY + height) };
    cursorY += height;
    return row;
}

void CategoryPanel::updateHeader(const Pointer& pointer) {
    const Box panel = bounds();
    const float rowHeight = Theme::pixels(Theme::RowUnits);
    const Box header{ panel.min, ImVec2(panel.max.x, panel.min.y + rowHeight) };
    const Box button{ ImVec2(panel.max.x - rowHeight, panel.min.y), header.max };
    if (pointer.isOver(header) && (pointer.rightPressed || (pointer.leftPressed && pointer.isOver(button)))) {
        collapsed = !collapsed;
        scroll = 0.0f;
    } else if (pointer.isOver(header) && pointer.leftPressed) {
        dragging = true;
        grabOffset = ImVec2(pointer.position.x - panel.min.x, pointer.position.y - panel.min.y);
    }
    if (!dragging) return;
    const ImVec2 screen = ImGui::GetIO().DisplaySize;
    left = std::clamp((pointer.position.x - grabOffset.x) / screen.x, 0.0f, 1.0f);
    top = std::clamp((pointer.position.y - grabOffset.y) / screen.y, 0.0f, 1.0f);
}

void CategoryPanel::drawHeader(const Painter& painter) const {
    const Box panel = bounds();
    const float rowHeight = Theme::pixels(Theme::RowUnits);
    const Box header{ panel.min, ImVec2(panel.max.x, panel.min.y + rowHeight) };
    const std::string symbol = collapsed ? "+" : "-";
    const float padding = Theme::pixels(Theme::PaddingUnits);
    painter.fill(header, Theme::colors().header);
    painter.fill({ ImVec2(header.min.x, header.max.y), ImVec2(header.max.x, header.max.y + Theme::pixels(Theme::LineUnits)) }, Theme::colors().accent);
    centerText(painter, header, header.min.x + padding, Theme::colors().title, title);
    centerText(painter, header, header.max.x - padding - painter.textWidth(symbol), Theme::colors().symbol, symbol);
}

void CategoryPanel::draw(ImDrawList* drawList, const Pointer& pointer) {
    if (!pointer.leftDown) release();
    hoveredDescription.clear();
    const Painter painter(drawList, Theme::pixels(Theme::TextUnits));
    settingsWidth = findSettingsWidth(painter);
    updateHeader(pointer);
    drawHeader(painter);
    if (collapsed) return;
    const Box panel = bounds();
    const float rowHeight = Theme::pixels(Theme::RowUnits);
    const Box body{ ImVec2(panel.min.x, panel.min.y + rowHeight + Theme::pixels(Theme::LineUnits)), panel.max };
    if (pointer.isOver(body)) scroll -= pointer.wheel * rowHeight * RowsPerWheelStep;
    scroll = std::round(std::clamp(scroll, 0.0f, std::max(0.0f, contentHeight() - body.height())));
    const bool usesPointer = isHolding() || pointer.isOver(body);
    const Pointer inside = usesPointer ? pointer : Pointer::absent();
    painter.fill(body, Theme::colors().body);
    drawList->PushClipRect(body.min, body.max, true);
    cursorY = body.min.y - scroll;
    for (const auto& module : ModuleManager::getModules()) {
        if (shows(*module)) drawModule(painter, *module, inside);
    }
    drawList->PopClipRect();
}

void CategoryPanel::drawRow(const Painter& painter, const Box& row, const std::string& label, const std::string& value, ImU32 labelColor) const {
    const float padding = Theme::pixels(Theme::PaddingUnits);
    centerText(painter, row, row.min.x + padding, labelColor, label);
    if (!value.empty()) centerText(painter, row, row.max.x - padding - painter.textWidth(value), Theme::colors().dimText, value);
}

void CategoryPanel::drawModule(const Painter& painter, Module& module, const Pointer& pointer) {
    const Box row = nextRow(Theme::pixels(Theme::RowUnits));
    const bool hovered = pointer.isOver(row) && !isHolding();
    const bool enabled = module.isEnabled();
    const bool wasExpanded = expandedModules.contains(&module);
    if (enabled) painter.fill(row, Theme::colors().enabled);
    if (hovered) {
        painter.fill(row, Theme::Hovered);
        hoveredDescription = module.getDescription();
        if (pointer.leftPressed && !dynamic_cast<ClickGui*>(&module)) GameThread::post([&module] { module.setEnabled(!module.isEnabled()); });
        if (pointer.rightPressed) toggleMember<const Module*>(expandedModules, &module);
    }
    drawRow(painter, row, module.getName(), wasExpanded ? "-" : "+", enabled ? Theme::colors().enabledText : Theme::colors().dimText);
    if (wasExpanded) drawSettings(painter, module, hovered ? Pointer::absent() : pointer);
}

void CategoryPanel::drawSettings(const Painter& painter, Module& module, const Pointer& pointer) {
    const Box panel = bounds();
    painter.fill({ ImVec2(panel.min.x, cursorY), ImVec2(panel.max.x, cursorY + settingsHeight(module)) }, Theme::colors().settings);
    drawKeybind(painter, module, pointer);
    for (const auto& setting : module.getSettings()) {
        if (setting->isVisible()) drawSetting(painter, *setting, pointer);
    }
}

void CategoryPanel::drawSetting(const Painter& painter, Setting& setting, const Pointer& pointer) {
    const float indent = Theme::pixels(Theme::IndentUnits);
    const Box row = nextRow(Theme::pixels(Theme::RowUnits), indent);
    const bool hovered = pointer.isOver(row) && !isHolding();
    const bool pressed = hovered && pointer.leftPressed;
    if (auto* slider = dynamic_cast<SliderSetting*>(&setting)) {
        if (pressed) heldSlider = slider;
        if (heldSlider == slider) slider->setFraction(std::clamp((pointer.position.x - row.min.x) / row.width(), 0.0f, 1.0f));
        painter.fill({ row.min, ImVec2(std::round(row.min.x + row.width() * slider->fraction()), row.max.y) }, Theme::colors().slider);
        drawRow(painter, row, setting.getName(), slider->valueText(), Theme::colors().text);
    } else if (auto* toggle = dynamic_cast<ToggleSetting*>(&setting)) {
        if (pressed) toggle->toggle();
        drawRow(painter, row, setting.getName(), toggle->value ? "On" : "Off", toggle->value ? Theme::colors().enabledText : Theme::colors().dimText);
    } else if (const auto* button = dynamic_cast<ButtonSetting*>(&setting)) {
        if (pressed) button->press();
        drawRow(painter, row, setting.getName(), {}, Theme::colors().text);
    } else if (auto* text = dynamic_cast<TextSetting*>(&setting)) {
        if (pressed) ClickGuiScreen::startTyping(text);
        drawRow(painter, row, setting.getName(), typedText(*text), Theme::colors().text);
    } else if (auto* mode = dynamic_cast<ModeSetting*>(&setting)) {
        if (pressed)
            mode->cycle(1);
        else if (hovered && pointer.rightPressed)
            mode->cycle(-1);
        drawRow(painter, row, setting.getName(), mode->current(), Theme::colors().text);
    } else if (auto* color = dynamic_cast<ColorSetting*>(&setting)) {
        const bool wasExpanded = expandedColors.contains(color);
        const float side = swatchSide(row.height());
        const float edge = std::floor((row.height() - side) * 0.5f);
        const float swatchRight = row.max.x - Theme::pixels(Theme::PaddingUnits);
        const Box swatch{ ImVec2(swatchRight - side * 2.0f, row.min.y + edge), ImVec2(swatchRight, row.min.y + edge + side) };
        drawRow(painter, row, setting.getName(), {}, Theme::colors().text);
        painter.fill(swatch, Theme::Black);
        painter.fill(swatch, Painter::pack(color->get()));
        if (wasExpanded) {
            const Box area = nextRow(ColorSquare::height(row.width()), indent);
            if (pointer.isOver(area) && pointer.leftPressed) pickerHeld = true;
            colorSquare.draw(painter, area, *color, pointer);
        }
        if (pressed || (hovered && pointer.rightPressed)) toggleMember<const Setting*>(expandedColors, color);
    }
    if (hovered) painter.fill(row, Theme::Hovered);
}

void CategoryPanel::drawKeybind(const Painter& painter, Module& module, const Pointer& pointer) {
    const Box row = nextRow(Theme::pixels(Theme::RowUnits), Theme::pixels(Theme::IndentUnits));
    const bool hovered = pointer.isOver(row) && !isHolding();
    if (hovered && pointer.leftPressed) ClickGuiScreen::startCapture(&module);
    if (hovered) painter.fill(row, Theme::Hovered);
    drawRow(painter, row, "Bind", keybindText(module), Theme::colors().text);
}
