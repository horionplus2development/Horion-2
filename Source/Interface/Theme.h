#pragma once

#include <ImGui/Imgui.h>
#include <algorithm>
#include <array>
#include <iterator>
#include <string>
#include <vector>

class Theme {
public:
    struct Colors {
        ImU32 header;
        ImU32 title;
        ImU32 symbol;
        ImU32 body;
        ImU32 settings;
        ImU32 enabled;
        ImU32 slider;
        ImU32 accent;
        ImU32 text;
        ImU32 enabledText;
        ImU32 dimText;
        ImU32 hudRow;
    };

    static constexpr ImU32 Backdrop = IM_COL32(0, 0, 0, 90);
    static constexpr ImU32 Hovered = IM_COL32(255, 255, 255, 18);
    static constexpr ImU32 White = IM_COL32(255, 255, 255, 255);
    static constexpr ImU32 Black = IM_COL32(0, 0, 0, 255);

    static constexpr float TextUnits = 16.0f;
    static constexpr float RowUnits = 20.0f;
    static constexpr float PanelUnits = 148.0f;
    static constexpr float PaddingUnits = 5.0f;
    static constexpr float IndentUnits = 4.0f;
    static constexpr float LineUnits = 1.0f;

    static float pixels(float units);
    static std::vector<std::string> names();
    static const Colors& colors();

private:
    static constexpr float HeaderShade = 0.76f;
    static constexpr float SettingsShade = 0.73f;
    static constexpr float HudRowShade = 0.52f;
    static constexpr float EnabledAccent = 0.44f;
    static constexpr float SliderAccent = 0.59f;
    struct Shade {
        float red;
        float green;
        float blue;
    };
    struct Palette {
        const char* name;
        Shade body;
        Shade accent;
        Shade dimText;
    };
    static constexpr Palette Palettes[] = {
        { "Classic", { 9, 58, 65 }, { 48, 150, 162 }, { 170, 180, 182 } },
        { "Midnight", { 14, 18, 44 }, { 78, 104, 210 }, { 166, 172, 196 } },
        { "Ocean", { 8, 36, 72 }, { 44, 140, 220 }, { 164, 180, 200 } },
        { "Arctic", { 30, 50, 66 }, { 104, 162, 194 }, { 180, 194, 204 } },
        { "Mint", { 14, 54, 44 }, { 56, 168, 130 }, { 170, 192, 184 } },
        { "Forest", { 18, 44, 24 }, { 96, 168, 84 }, { 170, 186, 170 } },
        { "Matrix", { 8, 24, 10 }, { 40, 170, 60 }, { 140, 180, 146 } },
        { "Toxic", { 26, 34, 8 }, { 124, 164, 24 }, { 178, 186, 150 } },
        { "Gold", { 46, 36, 10 }, { 212, 164, 44 }, { 196, 186, 158 } },
        { "Sunset", { 62, 26, 30 }, { 238, 116, 64 }, { 204, 178, 172 } },
        { "Ember", { 30, 16, 10 }, { 232, 92, 28 }, { 192, 172, 162 } },
        { "Crimson", { 52, 10, 16 }, { 206, 48, 62 }, { 200, 170, 172 } },
        { "Blood Moon", { 24, 8, 10 }, { 168, 24, 32 }, { 184, 160, 162 } },
        { "Sakura", { 66, 28, 46 }, { 232, 120, 164 }, { 208, 180, 192 } },
        { "Nebula", { 28, 14, 52 }, { 214, 72, 190 }, { 190, 170, 200 } },
        { "Amethyst", { 38, 16, 62 }, { 154, 84, 220 }, { 188, 174, 204 } },
        { "Lavender", { 48, 42, 72 }, { 168, 150, 228 }, { 190, 186, 208 } },
        { "Coffee", { 46, 32, 24 }, { 176, 126, 88 }, { 194, 180, 170 } },
        { "Slate", { 36, 42, 50 }, { 124, 142, 164 }, { 178, 184, 192 } },
        { "Monochrome", { 20, 20, 20 }, { 150, 150, 150 }, { 172, 172, 172 } },
    };

    struct CopiedTheme {
        const char* name;
        Colors colors;
    };
    static constexpr CopiedTheme CopiedThemes[] = {
        { "NG",
            { .header = IM_COL32(0, 0, 0, 51),
                .title = IM_COL32(184, 0, 255, 255),
                .symbol = IM_COL32(184, 0, 255, 255),
                .body = IM_COL32(0, 0, 0, 51),
                .settings = IM_COL32(0, 0, 0, 51),
                .enabled = IM_COL32(0, 0, 0, 0),
                .slider = IM_COL32(184, 0, 255, 110),
                .accent = IM_COL32(184, 0, 255, 255),
                .text = IM_COL32(255, 255, 255, 255),
                .enabledText = IM_COL32(0, 255, 255, 255),
                .dimText = IM_COL32(255, 255, 255, 255),
                .hudRow = IM_COL32(0, 0, 0, 51) } },
        { "Pixel",
            { .header = IM_COL32(13, 29, 48, 255),
                .title = IM_COL32(255, 255, 255, 255),
                .symbol = IM_COL32(255, 255, 255, 255),
                .body = IM_COL32(16, 16, 16, 255),
                .settings = IM_COL32(16, 16, 16, 255),
                .enabled = IM_COL32(26, 26, 26, 255),
                .slider = IM_COL32(85, 85, 85, 255),
                .accent = IM_COL32(64, 64, 64, 255),
                .text = IM_COL32(255, 255, 255, 255),
                .enabledText = IM_COL32(255, 255, 255, 255),
                .dimText = IM_COL32(200, 200, 200, 255),
                .hudRow = IM_COL32(16, 16, 16, 102) } },
        { "Bolt",
            { .header = IM_COL32(50, 235, 140, 255),
                .title = IM_COL32(22, 22, 22, 255),
                .symbol = IM_COL32(22, 22, 22, 255),
                .body = IM_COL32(22, 22, 22, 255),
                .settings = IM_COL32(22, 22, 22, 255),
                .enabled = IM_COL32(0, 0, 0, 0),
                .slider = IM_COL32(50, 235, 140, 110),
                .accent = IM_COL32(50, 235, 140, 255),
                .text = IM_COL32(255, 255, 255, 255),
                .enabledText = IM_COL32(3, 252, 252, 255),
                .dimText = IM_COL32(255, 255, 255, 255),
                .hudRow = IM_COL32(22, 22, 22, 150) } },
        { "Badman",
            { .header = IM_COL32(0, 0, 0, 255),
                .title = IM_COL32(255, 255, 255, 255),
                .symbol = IM_COL32(255, 0, 0, 255),
                .body = IM_COL32(0, 0, 0, 255),
                .settings = IM_COL32(0, 0, 0, 255),
                .enabled = IM_COL32(0, 0, 0, 0),
                .slider = IM_COL32(255, 0, 0, 130),
                .accent = IM_COL32(255, 0, 0, 255),
                .text = IM_COL32(255, 255, 255, 255),
                .enabledText = IM_COL32(255, 0, 0, 255),
                .dimText = IM_COL32(255, 255, 255, 255),
                .hudRow = IM_COL32(0, 0, 0, 150) } },
        { "Lunes",
            { .header = IM_COL32(16, 16, 16, 255),
                .title = IM_COL32(255, 255, 255, 255),
                .symbol = IM_COL32(255, 255, 255, 255),
                .body = IM_COL32(16, 16, 16, 255),
                .settings = IM_COL32(16, 16, 16, 255),
                .enabled = IM_COL32(26, 26, 26, 255),
                .slider = IM_COL32(85, 85, 85, 255),
                .accent = IM_COL32(64, 64, 64, 255),
                .text = IM_COL32(255, 255, 255, 255),
                .enabledText = IM_COL32(255, 255, 255, 255),
                .dimText = IM_COL32(200, 200, 200, 255),
                .hudRow = IM_COL32(16, 16, 16, 102) } },
        { "Synthetic",
            { .header = IM_COL32(20, 20, 20, 255),
                .title = IM_COL32(50, 200, 220, 255),
                .symbol = IM_COL32(50, 200, 220, 255),
                .body = IM_COL32(36, 36, 36, 255),
                .settings = IM_COL32(36, 36, 36, 255),
                .enabled = IM_COL32(60, 245, 168, 60),
                .slider = IM_COL32(60, 245, 168, 80),
                .accent = IM_COL32(50, 200, 220, 255),
                .text = IM_COL32(60, 245, 168, 255),
                .enabledText = IM_COL32(60, 245, 168, 255),
                .dimText = IM_COL32(60, 245, 168, 255),
                .hudRow = IM_COL32(20, 20, 20, 150) } },
        { "Infernus",
            { .header = IM_COL32(255, 128, 0, 255),
                .title = IM_COL32(255, 255, 255, 255),
                .symbol = IM_COL32(255, 255, 255, 255),
                .body = IM_COL32(20, 20, 20, 255),
                .settings = IM_COL32(20, 20, 20, 255),
                .enabled = IM_COL32(255, 128, 0, 153),
                .slider = IM_COL32(200, 200, 200, 77),
                .accent = IM_COL32(255, 128, 0, 255),
                .text = IM_COL32(255, 255, 255, 255),
                .enabledText = IM_COL32(255, 255, 255, 255),
                .dimText = IM_COL32(255, 255, 255, 255),
                .hudRow = IM_COL32(20, 20, 20, 150) } },
    };

    static Shade mix(const Shade& from, const Shade& to, float amount);
    static ImU32 pack(const Shade& shade, int alpha);
    static Colors colorsFrom(const Palette& palette);
};
