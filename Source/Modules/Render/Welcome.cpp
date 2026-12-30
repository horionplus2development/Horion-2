#include "Welcome.h"

Welcome::Welcome() : Module("Welcome", "Welcomes you at the top of the screen", Category::Render) {
    worksOnLatest = true;
    textMode = add<ModeSetting>("Text Mode", std::vector<std::string>{ "Slime", "Horion+2", "Xin Chao", "Ditmemay" }, WelcomeText);
    positionX = add<SliderSetting>("Position X %", 50.0f, 0.0f, 100.0f, 0.5f);
    positionY = add<SliderSetting>("Position Y %", 3.0f, 0.0f, 100.0f, 0.5f);
    scale = add<SliderSetting>("Scale", 1.0f, 0.5f, 1.5f, 0.1f);
}

void Welcome::onUpdate(LocalPlayer* player) { playerName.set(GameText::plainName(player->getNameTag())); }

std::string Welcome::greeting() const {
    const std::string name = playerName.get();
    if (textMode->selected == Slime) return "wsg my slime " + name + " :^)";
    if (textMode->selected == XinChao) return "Xin Chao " + name;
    if (textMode->selected == Ditmemay) return "Ditmemay " + name + " =))";
    return "Welcome to Horion+2 " + name;
}

void Welcome::onRenderInterface(void*) {
    if (!InterfacePainter::isReady() || Interface::hidesOtherHud() || (!Interface::isPlaying() && !ClickGuiScreen::isOpen())) return;
    const Vec2 screen = InterfacePainter::screenSize();
    const Vec2 center{ std::floor(screen.x * positionX->value / 100.0f), std::floor(screen.y * positionY->value / 100.0f) };
    InterfacePainter::centeredText(center, greeting(), ModuleManager::get<Interface>()->colorAt(1), scale->value);
}
