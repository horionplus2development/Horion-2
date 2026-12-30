#include "ClickGui.h"

ClickGui::ClickGui() : Module("ClickGUI", "Opens this menu", Category::Client, VK_INSERT) {
    worksOnLatest = true;
    font = add<ModeSetting>("Font", FontLibrary::names());
    scale = add<SliderSetting>("Scale", 1.0f, 0.5f, 2.0f, 0.05f);
}

void ClickGui::onEnable() { setEnabled(false); }
void ClickGui::onKeybind() { ClickGuiScreen::open(); }
