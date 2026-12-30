#pragma once

#include <Core/Shared.h>
#include <Math/Vector.h>
#include <Settings/ColorSetting.h>
#include <array>
#include <atomic>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

class Painter;

class InterfacePainter {
public:
    static constexpr float LineHeight = 10.0f;

    static void begin(void* interfaceContext) { context = interfaceContext; }
    static void end() { context = nullptr; }
    static void beginItems() { drawsItems = true; }
    static void endItems() { drawsItems = false; }
    static bool isDrawingItems() { return drawsItems; }
    static void captureFont(void* gameFont);
    static bool isReady() { return isRecording || drawsItems ? isMeasured.load() : context && font.load(); }
    static void beginRecording();
    static void publishRecording();
    static void clearRecording();
    static void drawRecording();

    static Vec2 screenSize();
    static void setHungerCorner(const Vec2& corner) { hungerCorner = corner; }
    static Vec2 getHungerCorner();
    static float textWidth(const std::string& text, float scale = 1.0f);
    static void text(const Vec2& position, const std::string& text, const Color& color, float scale = 1.0f, bool hasShadow = true);
    static void centeredText(const Vec2& center, const std::string& text, const Color& color, float scale = 1.0f, bool hasShadow = true);
    static void fill(float left, float top, float right, float bottom, const Color& color);

private:
    static constexpr float TextAreaSize = 1000.0f;
    static constexpr float TextLift = 1.0f;
    static constexpr float UsualHungerX = 91.0f;
    static constexpr float UsualHungerY = 39.0f;

    struct Area {
        float left;
        float right;
        float top;
        float bottom;
    };

    struct TextStyle {
        float scale = 1.0f;
        float linePadding = 0.0f;
        bool hasShadow = true;
        bool showsColorCodes = false;
        bool hidesHyphen = false;
    };

    struct Caret {
        int position = -1;
        bool isVisible = false;
    };

    struct Command {
        Area area{};
        std::string text;
        Color color;
        float scale = 1.0f;
        bool hasShadow = true;
    };

    struct Recording {
        std::vector<Command> commands;
        float guiScale = 1.0f;
    };

    static constexpr float TextUnits = 9.0f;
    static constexpr float MeasuredSize = 32.0f;
    static constexpr int FirstLetter = 32;
    static constexpr int LetterCount = 128;
    static constexpr std::string_view FormattingSign = "\xC2\xA7";
    static constexpr std::string_view FormattingCodes = "0123456789abcdef";
    static constexpr uint32_t FormattingColors[] = { 0x000000, 0x0000AA, 0x00AA00, 0x00AAAA, 0xAA0000, 0xAA00AA, 0xFFAA00, 0xAAAAAA, 0x555555, 0x5555FF, 0x55FF55,
        0x55FFFF, 0xFF5555, 0xFF55FF, 0xFFFF55, 0xFFFFFF };

    static void measureLetters();
    static float recordedWidth(const std::string& text);
    static Color formattingColor(char code, const Color& current);
    static void drawText(const Painter& painter, const Command& command, float guiScale);

    static inline bool isRecording = false;
    static inline bool drawsItems = false;
    static inline std::atomic<bool> isMeasured = false;
    static inline const void* measuredFont = nullptr;
    static inline std::array<std::atomic<float>, LetterCount> letterWidths{};
    static inline Recording recording;
    static inline Shared<Recording> shown;
    static inline void* context = nullptr;
    static inline std::optional<Vec2> hungerCorner;
    static inline std::atomic<void*> font = nullptr;
};
