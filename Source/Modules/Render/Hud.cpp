#include "Hud.h"

Hud::Hud() : Module("HUD", "Shows the watermark, enabled modules and your position", Category::Render) {
    worksOnLatest = true;
    watermark = add<ToggleSetting>("Watermark", true);
    arrayList = add<ToggleSetting>("ArrayList", true);
    position = add<ToggleSetting>("Position", true);
    binds = add<ToggleSetting>("Show Binds", true);
    background = add<ToggleSetting>("Background", true);
    color = add<ColorSetting>("Color", 0.0f, 0.0f, 1.0f);
    size = add<SliderSetting>("Size", 17.0f, 10.0f, 40.0f, 1.0f);
}

ImU32 Hud::pastel(int letter) {
    const double turn = ImGui::GetTime() / PastelSeconds + letter * PastelSpread;
    return Painter::pack(Color::fromHue(static_cast<float>(turn - std::floor(turn)), PastelSaturation));
}

int Hud::blockCoordinate(float value) { return static_cast<int>(std::floor(value + FloorTolerance)); }

void Hud::onDisable() { location.set(std::nullopt); }

void Hud::onUpdate(LocalPlayer* player) {
    const Vec3 eyes = player->getPosition();
    const int x = blockCoordinate(eyes.x);
    const int y = blockCoordinate(eyes.y - EyeHeight);
    const int z = blockCoordinate(eyes.z);
    const std::optional<DimensionId> dimension = player->getDimension();
    Location current{ std::format("{}, {}, {}", x, y, z), {} };
    if (dimension == DimensionId::Overworld)
        current.otherDimension = std::format(" [{}, {}]", blockCoordinate(eyes.x / NetherScale), blockCoordinate(eyes.z / NetherScale));
    else if (dimension == DimensionId::Nether)
        current.otherDimension = std::format(" [{}, {}]", blockCoordinate(eyes.x * NetherScale), blockCoordinate(eyes.z * NetherScale));
    location.set(current);
}

void Hud::onRender() {
    if (Interface::hidesOtherHud()) return;
    const Painter painter(ImGui::GetBackgroundDrawList(), ScreenScale::pixels(size->value));
    if (watermark->value && !ModuleManager::get<Watermark>()->isEnabled()) drawWatermark(painter);
    if (arrayList->value && !ModuleManager::get<ArrayList>()->isEnabled()) drawArrayList(painter);
    if (position->value && !ModuleManager::get<Interface>()->showsPosition() && Client::getLocalPlayer() && !ClickGuiScreen::isOpen()) drawPosition(painter);
}

void Hud::drawWatermark(const Painter& painter) const {
    const float margin = ScreenScale::pixels(MarginUnits);
    float x = margin;
    painter.text(ImVec2(x, margin), Painter::pack(color->get()), PlainName);
    x += painter.textWidth(PlainName);
    int index = 0;
    for (const char letter : std::string(PastelName)) {
        const std::string text(1, letter);
        painter.text(ImVec2(x, margin), pastel(index++), text);
        x += painter.textWidth(text);
    }
}

void Hud::drawArrayList(const Painter& painter) const {
    struct Row {
        std::string name;
        std::string details;
        float nameWidth;
        float width;
    };
    std::vector<Row> rows;
    for (const auto& module : ModuleManager::getModules()) {
        if (!module->isEnabled() || module->isHidden()) continue;
        const std::string moduleStatus = module->getStatus();
        std::string details = moduleStatus.empty() ? std::string() : std::format(" [{}]", moduleStatus);
        if (binds->value && module->getKeybind()) details += std::format(" [{}]", KeyNames::nameOf(module->getKeybind()));
        const float nameWidth = painter.textWidth(module->getName());
        const float width = nameWidth + painter.textWidth(details);
        rows.push_back({ module->getName(), std::move(details), nameWidth, width });
    }
    std::stable_sort(rows.begin(), rows.end(), [](const Row& first, const Row& second) { return first.width > second.width; });
    const float rowHeight = painter.textSize() + ScreenScale::pixels(RowSpacingUnits);
    const float gap = ScreenScale::pixels(TextGapUnits);
    const float right = ImGui::GetIO().DisplaySize.x - ScreenScale::pixels(SideLineUnits);
    const ImU32 textColor = Painter::pack(color->get());
    float y = 0.0f;
    for (const Row& row : rows) {
        const float x = right - gap - row.width;
        if (background->value) painter.fill({ ImVec2(x - gap, y), ImVec2(right, y + rowHeight) }, Theme::colors().hudRow);
        const float textY = y + std::floor((rowHeight - painter.textSize()) * 0.5f);
        painter.text(ImVec2(x, textY), textColor, row.name);
        painter.text(ImVec2(x + row.nameWidth, textY), Theme::colors().dimText, row.details);
        y += rowHeight;
    }
    if (!rows.empty()) painter.fill({ ImVec2(right, 0.0f), ImVec2(ImGui::GetIO().DisplaySize.x, y) }, Theme::colors().accent);
}

void Hud::drawPosition(const Painter& painter) const {
    const std::optional<Location> current = location.get();
    if (!current) return;
    const float margin = ScreenScale::pixels(MarginUnits);
    const float y = ImGui::GetIO().DisplaySize.y - margin - painter.textSize();
    painter.text(ImVec2(margin, y), Painter::pack(color->get()), current->coordinates);
    painter.text(ImVec2(margin + painter.textWidth(current->coordinates), y), Theme::colors().dimText, current->otherDimension);
}
