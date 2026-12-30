#include "ClientTheme.h"

ClientTheme::ClientTheme() : Module("Theme", "Changes the colors of the menu and HUD, left or right click Colors to switch", Category::Client) {
    worksOnLatest = true;
    colors = add<ModeSetting>("Colors", Theme::names());
}

void ClientTheme::onEnable() { setEnabled(false); }
