#include "Interface.h"

Interface::Interface() : Module("Interface", "Shows your position, speed and FPS, and colors Watermark, ArrayList and Welcome", Category::Render) {
    worksOnLatest = true;
    theme = add<ModeSetting>("Theme", std::vector<std::string>{ "New", "Old" }, NewTheme);
    mode = add<ModeSetting>("Color", std::vector<std::string>{ "Rainbow", "Astolfo", "Wave", "RGBWave" });
    saturation = add<SliderSetting>("Saturation", 1.0f, 0.0f, 1.0f, 0.05f);
    separation = add<SliderSetting>("Separation", 70.0f, 1.0f, 200.0f, 1.0f);
    firstColor = add<ColorSetting>("First Color", 0.0f, 0.0f, 1.0f);
    secondColor = add<ColorSetting>("Second Color", 0.0f, 0.0f, 0.125f);
    opacity = add<SliderSetting>("Opacity", 150.0f, 0.0f, 255.0f, 1.0f);
    oldColor = add<ColorSetting>("Old Color", 0.333f, 1.0f, 1.0f);
    outline = add<ToggleSetting>("Outline", true);
    fps = add<ToggleSetting>("FPS", true);
    speed = add<ToggleSetting>("Speed", true);
    position = add<ToggleSetting>("Position", true);
    for (Setting* setting : std::initializer_list<Setting*>{ mode, separation, opacity, outline, fps, speed, position })
        setting->showWhen([this] { return theme->selected == NewTheme; });
    saturation->showWhen([this] { return theme->selected == NewTheme && (mode->selected == Rainbow || mode->selected == RgbWave); });
    firstColor->showWhen([this] { return theme->selected == NewTheme && (mode->selected == Wave || mode->selected == RgbWave); });
    secondColor->showWhen([this] { return theme->selected == NewTheme && (mode->selected == Wave || mode->selected == RgbWave); });
    oldColor->showWhen([this] { return theme->selected == OldTheme; });
}

void Interface::onDisable() { reading.set(std::nullopt); }

bool Interface::isPlaying() {
    ClientInstance* clientInstance = Client::getClientInstance();
    return clientInstance && Client::getLocalPlayer() && clientInstance->isPlaying() && !ClickGuiScreen::isOpen();
}

bool Interface::hidesOtherHud() {
    const auto* self = ModuleManager::get<Interface>();
    return self->isEnabled() && self->theme->selected == OldTheme;
}

int64_t Interface::milliseconds() { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

float Interface::waveAmount(int64_t time) {
    const float amount = static_cast<float>(time % WaveMilliseconds) / WaveMilliseconds;
    return time / WaveMilliseconds % 2 == 0 ? amount : 1.0f - amount;
}

Color Interface::astolfo(int offset, int total) {
    const int64_t time = milliseconds() % AstolfoMilliseconds + static_cast<int64_t>(total - offset) * 9;
    const float hue = static_cast<float>(time % AstolfoMilliseconds) / AstolfoMilliseconds;
    return Color::fromHue((hue > 0.5f ? 1.0f - hue : hue) + 0.5f, AstolfoSaturation);
}

Color Interface::colorAt(int index) const {
    const int64_t now = milliseconds();
    if (mode->selected == Rainbow) {
        const int64_t time = (now - static_cast<int64_t>(index) * 4) % RainbowMilliseconds;
        return Color::fromHue(static_cast<float>(time) / RainbowMilliseconds, saturation->value);
    }
    if (mode->selected == Astolfo) return astolfo(index / 5, AstolfoTotal);
    const Color wave = Color::mix(firstColor->get(), secondColor->get(), waveAmount(now - static_cast<int64_t>(index) * 3));
    if (mode->selected == Wave) return wave;
    const Color rainbow = Color::fromHue(static_cast<float>(now % SlowRainbowMilliseconds) / SlowRainbowMilliseconds, saturation->value);
    return { wave.red * rainbow.red, wave.green * rainbow.green, wave.blue * rainbow.blue, wave.alpha };
}

void Interface::onUpdate(LocalPlayer* player) {
    const Vec3 eyes = player->getPosition();
    const float blocksPerSecond = (eyes - player->getPreviousPosition()).horizontalLength() * TicksPerSecond;
    const int feet = blockCoordinate(eyes.y - Actor::EyeHeight);
    reading.set(Reading{ std::format("Speed: {:.1f}", std::floor(blocksPerSecond * 10.0f) / 10.0f),
        std::format("Position: {} {} {}", blockCoordinate(eyes.x), feet, blockCoordinate(eyes.z)), "Welcome " + GameText::plainName(player->getNameTag()),
        std::format("XYZ: X: {} Y: {} Z: {}", blockCoordinate(eyes.x), feet, blockCoordinate(eyes.z)), describeOtherDimension(player, eyes, feet),
        player->isInLiquid() });
}

std::string Interface::describeOtherDimension(const LocalPlayer* player, const Vec3& eyes, int feet) {
    const std::optional<DimensionId> dimension = player->getDimension();
    if (dimension == DimensionId::Overworld)
        return std::format("Nether: X: {} Y: {} Z: {}", blockCoordinate(eyes.x / NetherScale), feet, blockCoordinate(eyes.z / NetherScale));
    if (dimension == DimensionId::Nether)
        return std::format("Overworld: X: {} Y: {} Z: {}", blockCoordinate(eyes.x * NetherScale), feet, blockCoordinate(eyes.z * NetherScale));
    return {};
}

void Interface::countFrame() {
    const int64_t now = milliseconds();
    ++countedFrames;
    if (now - secondStarted < 1000) return;
    framesPerSecond = countedFrames;
    countedFrames = 0;
    secondStarted = now;
}

void Interface::drawLines(const std::vector<Line>& lines) const {
    const Color color = colorAt(1);
    const Color shade{ 0.0f, 0.0f, 0.0f, opacity->value / 255.0f };
    float top = InterfacePainter::screenSize().y;
    for (const Line& line : lines) top -= line.height;
    float previousEnd = ScreenEdge;
    for (const Line& line : lines) {
        const float end = TextEnd + InterfacePainter::textWidth(line.text);
        const float bottom = top + line.height;
        InterfacePainter::fill(ScreenEdge, top, end, bottom, shade);
        if (outline->value) {
            InterfacePainter::fill(std::min(previousEnd, end), top - 1.0f, std::max(previousEnd, end) + 1.0f, top, color);
            InterfacePainter::fill(end, top, end + 1.0f, bottom, color);
        }
        InterfacePainter::text({ TextX, top + line.textOffset }, line.text, color);
        previousEnd = end;
        top = bottom;
    }
}

void Interface::drawNewTheme(const Reading& current) const {
    std::vector<Line> lines;
    if (fps->value) lines.push_back({ std::format("FPS: {}", framesPerSecond), 10.0f, 2.0f });
    if (speed->value) lines.push_back({ current.speed, 12.0f, 4.0f });
    if (position->value) lines.push_back({ current.position, 16.0f, 4.0f });
    drawLines(lines);
}

float Interface::avoidHotbar(float bottom, float width) {
    const Vec2 hunger = InterfacePainter::getHungerCorner();
    const bool isBlocked = EdgeGap + width > hunger.x - HotbarWidth;
    return isBlocked ? std::min(bottom, hunger.y - ArmorRowHeight) : bottom;
}

void Interface::drawOldTheme(void* interfaceContext, const Reading& current) const {
    const LocalPlayer* player = Client::getLocalPlayer();
    const PlayerInventory* inventory = player->getInventory();
    const float center = InterfacePainter::screenSize().x * 0.5f;
    InterfacePainter::centeredText({ center, InterfacePainter::LineHeight * 0.5f + 1.0f }, current.welcome, oldColor->get(), LargeTextScale, false);
    float bottom = drawOldWatermark() - EdgeGap * 0.5f;
    for (const std::string& line : { current.otherDimension, current.coordinates }) {
        if (line.empty()) continue;
        bottom = avoidHotbar(bottom, InterfacePainter::textWidth(line)) - InterfacePainter::LineHeight;
        InterfacePainter::text({ EdgeGap, bottom }, line, {}, 1.0f, false);
    }
    if (inventory && interfaceContext) drawInventory(interfaceContext, *inventory, bottom - EdgeGap);
    if (interfaceContext) drawArmor(interfaceContext, player, current.isInLiquid);
    drawOldList();
}

float Interface::drawOldWatermark() const {
    constexpr Color Cyan{ 0.0f, 1.0f, 1.0f };
    constexpr float Height = InterfacePainter::LineHeight * LargeTextScale;
    const float width = InterfacePainter::textWidth(OldWatermark, LargeTextScale) + WatermarkPadding * 2.0f;
    const float bottom = avoidHotbar(InterfacePainter::screenSize().y - EdgeGap, width);
    const float top = bottom - Height;
    InterfacePainter::fill(EdgeGap, top, EdgeGap + width, bottom, { 0.0f, 0.0f, 0.0f, WatermarkShade });
    InterfacePainter::fill(EdgeGap, bottom, EdgeGap + width, bottom + 1.0f, {});
    InterfacePainter::text({ EdgeGap + WatermarkPadding, top + WatermarkPadding }, OldWatermark, Cyan, LargeTextScale, false);
    return top;
}

void Interface::drawOldList() const {
    std::vector<std::pair<float, std::string>> rows;
    for (const auto& module : ModuleManager::getModules()) {
        if (!module->isEnabled() || module->isHidden()) continue;
        std::string text = module->getName();
        if (module->getKeybind()) text += std::format(" [{}]", KeyNames::nameOf(module->getKeybind()));
        const float width = InterfacePainter::textWidth(text);
        rows.emplace_back(width, std::move(text));
    }
    std::sort(rows.rbegin(), rows.rend());
    const Vec2 screen = InterfacePainter::screenSize();
    float top = screen.y;
    for (const auto& [width, text] : rows) {
        top -= ListRowHeight;
        if (top < 0.0f) return;
        InterfacePainter::text({ screen.x - ListEdgeGap - width, top }, text, oldColor->get(), 1.0f, false);
    }
}

void Interface::drawInventory(void* interfaceContext, const PlayerInventory& inventory, float bottom) const {
    constexpr int Rows = (PlayerInventory::Size - PlayerInventory::HotbarSize) / SlotsPerRow;
    constexpr float Width = SlotWidth * SlotsPerRow;
    constexpr float Height = SlotHeight * Rows;
    constexpr float Right = EdgeGap + Width;
    const Color color = oldColor->get();
    const float lowest = avoidHotbar(bottom, Width);
    const float top = lowest - Height;
    InterfacePainter::fill(EdgeGap - 1.0f, top - 1.0f, Right + 1.0f, top, color);
    InterfacePainter::fill(EdgeGap - 1.0f, lowest, Right + 1.0f, lowest + 1.0f, color);
    InterfacePainter::fill(EdgeGap - 1.0f, top, EdgeGap, lowest, color);
    InterfacePainter::fill(Right, top, Right + 1.0f, lowest, color);
    for (int index = 0; index < Rows * SlotsPerRow; ++index) {
        const ItemStack* stack = inventory.getItem(PlayerInventory::HotbarSize + index);
        if (!stack || stack->isEmpty()) continue;
        const float x = EdgeGap + SlotWidth * static_cast<float>(index % SlotsPerRow) + SlotPadding;
        const float y = top + SlotHeight * static_cast<float>(index / SlotsPerRow) + SlotPadding;
        ItemPainter::draw(interfaceContext, stack, { x, y }, SmallItemScale);
        if (stack->getCount() > 1) InterfacePainter::text({ x + CountOffsetX, y + CountOffsetY }, std::to_string(stack->getCount()), {}, 1.0f, false);
    }
}

void Interface::drawArmor(void* interfaceContext, const LocalPlayer* player, bool isInLiquid) const {
    const Vec2 hunger = InterfacePainter::getHungerCorner();
    std::vector<const ItemStack*> stacks;
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) stacks.push_back(player->getArmor(slot));
    stacks.push_back(player->getOffhandItem());
    const float top = hunger.y - ArmorGap - ItemSize - (isInLiquid ? BubbleHeight : 0.0f);
    float x = hunger.x - ArmorStep * static_cast<float>(stacks.size());
    for (const ItemStack* stack : stacks) {
        if (stack && !stack->isEmpty()) ItemPainter::draw(interfaceContext, stack, { x, top }, 1.0f);
        x += ArmorStep;
    }
}

void Interface::onRenderInterface(void* interfaceContext) {
    if (!InterfacePainter::isDrawingItems()) countFrame();
    const std::optional<Reading> current = reading.get();
    if (!current || !InterfacePainter::isReady() || !Client::getLocalPlayer() || ClickGuiScreen::isOpen()) return;
    if (theme->selected == OldTheme)
        drawOldTheme(interfaceContext, *current);
    else
        drawNewTheme(*current);
}
