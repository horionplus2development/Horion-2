#pragma once

#include "ColorSquare.h"
#include "Pointer.h"
#include <Modules/Module.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <format>
#include <set>
#include <string>

class CategoryPanel {
public:
    CategoryPanel(Category category, const char* title);

    void draw(ImDrawList* drawList, const Pointer& pointer);
    Box bounds() const;
    bool isHolding() const { return dragging || heldSlider || pickerHeld; }
    void release();

    const std::string& getTitle() const { return title; }
    const std::string& getHoveredDescription() const { return hoveredDescription; }

    void setDefaultPosition(int column);
    bool shows(const Module& module) const { return module.getCategory() == category && module.isSupported(); }
    std::string serialize() const;
    void deserialize(const std::string& text);

private:
    static constexpr float DefaultLeftUnits = 20.0f;
    static constexpr float DefaultTopUnits = 40.0f;
    static constexpr float DefaultGapUnits = 10.0f;
    static constexpr float ReferenceWidth = 1920.0f;
    static constexpr float ReferenceHeight = 1080.0f;
    static constexpr float RowsPerWheelStep = 2.0f;
    static constexpr float SwatchShare = 0.6f;

    template <typename Value> static void toggleMember(std::set<Value>& members, Value value);
    static void centerText(const Painter& painter, const Box& row, float x, ImU32 color, const std::string& text);

    static float swatchSide(float rowHeight) { return std::round(rowHeight * SwatchShare); }
    static float valueWidth(const Painter& painter, const Setting& setting);
    static std::string keybindText(const Module& module);
    static std::string typedText(const TextSetting& setting);

    float panelWidth() const;
    float findSettingsWidth(const Painter& painter) const;
    float contentHeight() const;
    float settingsHeight(const Module& module) const;
    float settingHeight(const Setting& setting) const;
    Box nextRow(float height, float indent = 0.0f);

    void updateHeader(const Pointer& pointer);
    void drawHeader(const Painter& painter) const;
    void drawModule(const Painter& painter, Module& module, const Pointer& pointer);
    void drawSettings(const Painter& painter, Module& module, const Pointer& pointer);
    void drawSetting(const Painter& painter, Setting& setting, const Pointer& pointer);
    void drawKeybind(const Painter& painter, Module& module, const Pointer& pointer);
    void drawRow(const Painter& painter, const Box& row, const std::string& label, const std::string& value, ImU32 labelColor) const;

    const Category category;
    const std::string title;
    std::atomic<float> left = 0.0f;
    std::atomic<float> top = 0.0f;
    std::atomic<bool> collapsed = false;

    std::set<const Module*> expandedModules;
    std::set<const Setting*> expandedColors;
    const Setting* heldSlider = nullptr;
    ColorSquare colorSquare;
    bool pickerHeld = false;
    bool dragging = false;
    ImVec2 grabOffset{};
    float scroll = 0.0f;
    float settingsWidth = 0.0f;
    float cursorY = 0.0f;
    std::string hoveredDescription;
};
