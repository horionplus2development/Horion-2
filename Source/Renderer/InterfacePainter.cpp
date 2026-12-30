#include "InterfacePainter.h"
#include "Painter.h"
#include <Core/Client.h>
#include <Fonts/FontLibrary.h>
#include <Game/ClientInstance.h>
#include <Game/GameString.h>
#include <Memory/Access.h>
#include <Memory/VtableIndices.h>

void InterfacePainter::captureFont(void* gameFont) {
    void* none = nullptr;
    if (gameFont) font.compare_exchange_strong(none, gameFont);
}

void InterfacePainter::beginRecording() {
    const ClientInstance* clientInstance = Client::getClientInstance();
    recording = {};
    recording.guiScale = clientInstance ? clientInstance->getGuiScale() : 0.0f;
    isRecording = true;
}

void InterfacePainter::publishRecording() {
    isRecording = false;
    shown.set(std::move(recording));
}

void InterfacePainter::clearRecording() { shown.set({}); }

void InterfacePainter::measureLetters() {
    const void* selected = FontLibrary::selected();
    if (selected == measuredFont) return;
    const Painter painter(ImGui::GetBackgroundDrawList(), MeasuredSize);
    for (int letter = FirstLetter; letter < LetterCount; ++letter)
        letterWidths[letter] = painter.textWidth(std::string(1, static_cast<char>(letter)), MeasuredSize) / MeasuredSize;
    measuredFont = selected;
    isMeasured = true;
}

float InterfacePainter::recordedWidth(const std::string& text) {
    float width = 0.0f;
    for (size_t index = 0; index < text.size(); ++index) {
        if (std::string_view(text).substr(index).starts_with(FormattingSign)) {
            index += FormattingSign.size();
            continue;
        }
        const auto letter = static_cast<uint8_t>(text[index]);
        const bool continuesLetter = (letter & 0xC0) == 0x80;
        if (!continuesLetter) width += letterWidths[letter < LetterCount ? letter : 'n'];
    }
    return width * TextUnits;
}

Color InterfacePainter::formattingColor(char code, const Color& current) {
    const size_t index = FormattingCodes.find(code);
    if (index == std::string_view::npos) return current;
    const uint32_t packed = FormattingColors[index];
    return { static_cast<float>(packed >> 16 & 0xFF) / 255.0f, static_cast<float>(packed >> 8 & 0xFF) / 255.0f, static_cast<float>(packed & 0xFF) / 255.0f,
        current.alpha };
}

void InterfacePainter::drawText(const Painter& painter, const Command& command, float guiScale) {
    const float height = TextUnits * command.scale * guiScale;
    ImVec2 position(command.area.left * guiScale, command.area.top * guiScale);
    Color color = command.color;
    size_t start = 0;
    while (start < command.text.size()) {
        const size_t sign = std::min(command.text.find(FormattingSign, start), command.text.size());
        const std::string part = command.text.substr(start, sign - start);
        painter.stretchedText(position, height, Painter::pack(color), part, command.hasShadow);
        if (!part.empty()) position.x += painter.textWidth(part, height);
        const size_t code = sign + FormattingSign.size();
        if (code < command.text.size()) color = formattingColor(command.text[code], color);
        start = code + 1;
    }
}

void InterfacePainter::drawRecording() {
    measureLetters();
    const Recording current = shown.get();
    if (!std::isfinite(current.guiScale) || current.guiScale <= 0.0f) return;
    const Painter painter(ImGui::GetBackgroundDrawList(), MeasuredSize);
    for (const Command& command : current.commands) {
        const Area& area = command.area;
        if (command.text.empty())
            painter.fill({ ImVec2(area.left * current.guiScale, area.top * current.guiScale), ImVec2(area.right * current.guiScale, area.bottom * current.guiScale) },
                Painter::pack(command.color));
        else
            drawText(painter, command, current.guiScale);
    }
}

Vec2 InterfacePainter::screenSize() {
    const ClientInstance* clientInstance = Client::getClientInstance();
    const float guiScale = clientInstance ? clientInstance->getGuiScale() : 0.0f;
    if (!std::isfinite(guiScale) || guiScale <= 0.0f) return {};
    const Vec2 pixels = clientInstance->getScreenSize();
    return { pixels.x / guiScale, pixels.y / guiScale };
}

Vec2 InterfacePainter::getHungerCorner() {
    const Vec2 screen = screenSize();
    const bool isOnScreen = hungerCorner && hungerCorner->x > 0.0f && hungerCorner->x <= screen.x && hungerCorner->y > 0.0f && hungerCorner->y <= screen.y;
    return isOnScreen ? *hungerCorner : Vec2{ screen.x * 0.5f + UsualHungerX, screen.y - UsualHungerY };
}

float InterfacePainter::textWidth(const std::string& text, float scale) {
    if (!isReady() || text.empty()) return 0.0f;
    if (isRecording || drawsItems) return recordedWidth(text) * scale;
    const GameString gameText(text);
    return Memory::callVirtual<float>(context, VtableIndices::RenderContext::TextWidth, font.load(), &gameText, scale, false);
}

void InterfacePainter::text(const Vec2& position, const std::string& text, const Color& color, float scale, bool hasShadow) {
    if (drawsItems || !isReady() || text.empty()) return;
    if (isRecording) {
        recording.commands.push_back({ { position.x, position.x, position.y, position.y }, text, color, scale, hasShadow });
        return;
    }
    const GameString gameText(text);
    const float top = position.y - TextLift;
    const Area area{ position.x, position.x + TextAreaSize, top, top + TextAreaSize };
    const TextStyle style{ .scale = scale, .hasShadow = hasShadow };
    const Caret caret;
    Memory::callVirtual<void>(context, VtableIndices::RenderContext::Text, font.load(), &area, &gameText, &color, color.alpha, 0, &style, &caret);
}

void InterfacePainter::centeredText(const Vec2& center, const std::string& text, const Color& color, float scale, bool hasShadow) {
    InterfacePainter::text({ center.x - textWidth(text, scale) * 0.5f, center.y - LineHeight * 0.5f }, text, color, scale, hasShadow);
}

void InterfacePainter::fill(float left, float top, float right, float bottom, const Color& color) {
    if (drawsItems || (!context && !isRecording) || color.alpha <= 0.0f) return;
    const Area area{ left, right, top, bottom };
    if (isRecording) {
        recording.commands.push_back({ area, {}, color });
        return;
    }
    Memory::callVirtual<void>(context, VtableIndices::RenderContext::FillRectangle, &area, &color, color.alpha);
}
