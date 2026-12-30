#pragma once

#include <Modules/Module.h>

class Hud : public Module {
public:
    Hud();

    void onDisable() override;
    void onUpdate(LocalPlayer* player) override;
    void onRender() override;

private:
    static constexpr float MarginUnits = 4.0f;
    static constexpr float RowSpacingUnits = 2.0f;
    static constexpr float TextGapUnits = 3.0f;
    static constexpr float SideLineUnits = 2.0f;
    static constexpr float EyeHeight = 1.62f;
    static constexpr float FloorTolerance = 0.01f;
    static constexpr int NetherScale = 8;
    static constexpr double PastelSeconds = 6.0;
    static constexpr float PastelSpread = 0.06f;
    static constexpr float PastelSaturation = 0.35f;
    static constexpr const char* PlainName = "Horion";
    static constexpr const char* PastelName = "+2";

    static ImU32 pastel(int letter);
    static int blockCoordinate(float value);

    struct Location {
        std::string coordinates;
        std::string otherDimension;
    };

    void drawWatermark(const Painter& painter) const;
    void drawArrayList(const Painter& painter) const;
    void drawPosition(const Painter& painter) const;

    ToggleSetting* watermark;
    ToggleSetting* arrayList;
    ToggleSetting* position;
    ToggleSetting* binds;
    ToggleSetting* background;
    ColorSetting* color;
    SliderSetting* size;

    Shared<std::optional<Location>> location;
};
