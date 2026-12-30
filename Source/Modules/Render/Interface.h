#pragma once

#include <Modules/Module.h>

class Interface : public Module {
public:
    Interface();

    static bool isPlaying();
    static bool hidesOtherHud();
    static Color astolfo(int offset, int total);

    Color colorAt(int index) const;
    int getSeparation() const { return static_cast<int>(separation->value); }
    bool showsPosition() const { return isEnabled() && position->value; }

    bool drawsInterface() const override { return true; }
    void onDisable() override;
    void onUpdate(LocalPlayer* player) override;
    void onRenderInterface(void* interfaceContext) override;
    bool drawsItems() const override { return theme->selected == OldTheme; }
    void onRenderItems(void* interfaceContext) override { onRenderInterface(interfaceContext); }

private:
    static constexpr int64_t RainbowMilliseconds = 6000;
    static constexpr int64_t AstolfoMilliseconds = 3000;
    static constexpr int64_t SlowRainbowMilliseconds = 10000;
    static constexpr int64_t WaveMilliseconds = 1000;
    static constexpr int AstolfoTotal = 1000;
    static constexpr float AstolfoSaturation = 0.5f;
    static constexpr float TicksPerSecond = 20.0f;
    static constexpr float FloorTolerance = 0.01f;
    static constexpr float ScreenEdge = -3.0f;
    static constexpr float TextX = 3.0f;
    static constexpr float TextEnd = 4.0f;
    static constexpr const char* OldWatermark = "Horion+";
    static constexpr int NetherScale = 8;
    static constexpr int SlotsPerRow = 9;
    static constexpr float EdgeGap = 4.0f;
    static constexpr float LargeTextScale = 1.5f;
    static constexpr float WatermarkPadding = 1.0f;
    static constexpr float WatermarkShade = 0.4f;
    static constexpr float ListEdgeGap = 1.0f;
    static constexpr float ListRowHeight = 11.5f;
    static constexpr float SlotWidth = 17.0f;
    static constexpr float SlotHeight = 21.0f;
    static constexpr float SlotPadding = 2.0f;
    static constexpr float SmallItemScale = 0.7f;
    static constexpr float CountOffsetX = 6.0f;
    static constexpr float CountOffsetY = 9.0f;
    static constexpr float HotbarWidth = 182.0f;
    static constexpr float ArmorRowHeight = 11.0f;
    static constexpr float BubbleHeight = 10.0f;
    static constexpr float ArmorGap = 3.0f;
    static constexpr float ArmorStep = 17.0f;
    static constexpr float ItemSize = 16.0f;
    enum ThemeMode { NewTheme, OldTheme };
    enum ColorMode { Rainbow, Astolfo, Wave, RgbWave };

    struct Reading {
        std::string speed;
        std::string position;
        std::string welcome;
        std::string coordinates;
        std::string otherDimension;
        bool isInLiquid;
    };

    struct Line {
        std::string text;
        float height;
        float textOffset;
    };

    static int64_t milliseconds();
    static float waveAmount(int64_t time);
    static int blockCoordinate(float value) { return static_cast<int>(std::floor(value + FloorTolerance)); }

    void countFrame();
    void drawLines(const std::vector<Line>& lines) const;
    void drawNewTheme(const Reading& current) const;
    void drawOldTheme(void* interfaceContext, const Reading& current) const;
    void drawInventory(void* interfaceContext, const PlayerInventory& inventory, float bottom) const;
    void drawArmor(void* interfaceContext, const LocalPlayer* player, bool isInLiquid) const;
    static float avoidHotbar(float bottom, float width);
    float drawOldWatermark() const;
    void drawOldList() const;
    static std::string describeOtherDimension(const LocalPlayer* player, const Vec3& eyes, int feet);

    ModeSetting* theme;
    ModeSetting* mode;
    SliderSetting* saturation;
    SliderSetting* separation;
    ColorSetting* firstColor;
    ColorSetting* secondColor;
    SliderSetting* opacity;
    ColorSetting* oldColor;
    ToggleSetting* outline;
    ToggleSetting* fps;
    ToggleSetting* speed;
    ToggleSetting* position;

    Shared<std::optional<Reading>> reading;
    int64_t secondStarted = 0;
    int countedFrames = 0;
    int framesPerSecond = 0;
};
