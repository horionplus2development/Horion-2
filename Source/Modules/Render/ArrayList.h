#pragma once

#include <Modules/Module.h>

class ArrayList : public Module {
public:
    ArrayList();

    bool drawsInterface() const override { return true; }
    void onRenderInterface(void* interfaceContext) override;

private:
    static constexpr const char* FormattingSign = "\xC2\xA7";
    static constexpr float SortPadding = 5.0f;
    static constexpr float SlideInAmount = 0.25f;
    static constexpr float SlideOutSpeed = 4.0f;
    static constexpr float AnimationFrameRate = 60.0f;
    static constexpr float LongestStep = 6.0f;
    enum Style { Outline, Full, Split, Bar, Right, None };

    struct Slide {
        float in = 0.0f;
        float out = 0.0f;
    };

    struct Row {
        std::string text;
        float sortWidth;
        bool enabled;
        Slide* slide;

        bool operator<(const Row& other) const { return sortWidth == other.sortWidth ? text < other.text : sortWidth > other.sortWidth; }
    };

    struct Area {
        float left;
        float top;
        float right;
        float bottom;
    };

    static void fill(const Area& area, const Color& color) { InterfacePainter::fill(area.left, area.top, area.right, area.bottom, color); }
    static std::string tagged(const std::string& text) { return std::format(" {0}7[{0}f{1}{0}7]", FormattingSign, text); }

    std::string textOf(const Module& module) const;
    std::vector<Row> collectRows();
    float elapsedFrames();
    void drawRow(const Area& row, const Area& underline, const std::string& text, bool first, bool enabled, const Color& color) const;

    ModeSetting* style;
    ToggleSetting* bottom;
    ToggleSetting* modes;
    ToggleSetting* binds;
    SliderSetting* opacity;
    SliderSetting* scale;
    SliderSetting* spacing;

    std::unordered_map<const Module*, Slide> slides;
    std::chrono::steady_clock::time_point lastFrame;
};
