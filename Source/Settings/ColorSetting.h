#pragma once

#include "Setting.h"

struct Color {
    float red = 1.0f;
    float green = 1.0f;
    float blue = 1.0f;
    float alpha = 1.0f;

    static Color fromHue(float hue, float saturation = 1.0f, float brightness = 1.0f, float alpha = 1.0f);
    static Color mix(const Color& from, const Color& to, float amount);
};

class ColorSetting : public Setting {
public:
    ColorSetting(std::string name, float hue, float saturation, float brightness, float alpha = 1.0f)
        : Setting(std::move(name)), hue(hue), saturation(saturation), brightness(brightness), alpha(alpha) {}
    Color get() const { return Color::fromHue(hue, saturation, brightness, alpha); }
    std::string serialize() const override;
    void deserialize(const std::string& text) override;

    std::atomic<float> hue;
    std::atomic<float> saturation;
    std::atomic<float> brightness;
    std::atomic<float> alpha;
};
