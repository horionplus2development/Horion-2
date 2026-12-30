#pragma once

#include "Camera.h"
#include "Painter.h"
#include "ScreenScale.h"
#include "WorldBox.h"
#include <Core/Shared.h>
#include <Math/Vector.h>
#include <Settings/ColorSetting.h>
#include <algorithm>
#include <chrono>
#include <format>
#include <string>
#include <vector>

class DamageBoxes {
public:
    void show(const BlockPos& block, float damage);
    void clear();
    void update(bool showsDamage, float seconds);
    void drawBoxes(const Color& color, float fill) const;
    void drawDamage() const;

private:
    using Clock = std::chrono::steady_clock;
    static constexpr float TextPerBlock = 0.3f;
    static constexpr float SmallestText = 10.0f;
    static constexpr float LargestText = 40.0f;
    static constexpr ImU32 White = IM_COL32(255, 255, 255, 255);

    struct DamageBox {
        BlockPos block;
        float damage;
        Clock::time_point shown;
        float opacity;
    };

    struct Label {
        ImVec2 center;
        float height;
        std::string text;
    };

    std::vector<DamageBox> boxes;
    Shared<std::vector<Label>> labels;
};
