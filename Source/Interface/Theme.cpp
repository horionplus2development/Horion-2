#include "Theme.h"
#include <Client/ClickGui.h>
#include <Client/ClientTheme.h>
#include <Modules/ModuleManager.h>
#include <Renderer/ScreenScale.h>

Theme::Shade Theme::mix(const Shade& from, const Shade& to, float amount) {
    return { from.red + (to.red - from.red) * amount, from.green + (to.green - from.green) * amount, from.blue + (to.blue - from.blue) * amount };
}

ImU32 Theme::pack(const Shade& shade, int alpha) {
    const auto channel = [](float value) { return static_cast<int>(value + 0.5f); };
    return IM_COL32(channel(shade.red), channel(shade.green), channel(shade.blue), alpha);
}

Theme::Colors Theme::colorsFrom(const Palette& palette) {
    return {
        .header = pack(mix(Shade{}, palette.body, HeaderShade), 245),
        .title = White,
        .symbol = pack(palette.dimText, 255),
        .body = pack(palette.body, 230),
        .settings = pack(mix(Shade{}, palette.body, SettingsShade), 235),
        .enabled = pack(mix(palette.body, palette.accent, EnabledAccent), 235),
        .slider = pack(mix(palette.body, palette.accent, SliderAccent), 255),
        .accent = pack(palette.accent, 255),
        .text = White,
        .enabledText = White,
        .dimText = pack(palette.dimText, 255),
        .hudRow = pack(mix(Shade{}, palette.body, HudRowShade), 150),
    };
}

float Theme::pixels(float units) {
    static const ClickGui* clickGui = ModuleManager::get<ClickGui>();
    return ScreenScale::pixels(units, clickGui ? clickGui->getScale() : 1.0f);
}

std::vector<std::string> Theme::names() {
    std::vector<std::string> names;
    for (const Palette& palette : Palettes) names.push_back(palette.name);
    for (const CopiedTheme& copied : CopiedThemes) names.push_back(copied.name);
    return names;
}

const Theme::Colors& Theme::colors() {
    static const ClientTheme* theme = ModuleManager::get<ClientTheme>();
    static const auto themes = [] {
        std::array<Colors, std::size(Palettes) + std::size(CopiedThemes)> built{};
        for (size_t index = 0; index < std::size(Palettes); ++index) built[index] = colorsFrom(Palettes[index]);
        for (size_t index = 0; index < std::size(CopiedThemes); ++index) built[std::size(Palettes) + index] = CopiedThemes[index].colors;
        return built;
    }();
    return themes[theme ? theme->getSelected() : 0];
}
