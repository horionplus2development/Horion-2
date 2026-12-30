#include "FontLibrary.h"
#include "GoogleSans.h"
#include "PixelFont.h"
#include <Client/ClickGui.h>
#include <Modules/ModuleManager.h>

ImFont* FontLibrary::loadGoogleSans() {
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.PixelSnapH = true;
    return ImGui::GetIO().Fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(GoogleSans::Data), static_cast<int>(GoogleSans::Size), DefaultSize, &config);
}

std::vector<std::string> FontLibrary::names() { return { "Mojangles", "Google Sans" }; }
void FontLibrary::load() { fonts = { PixelFont::add("Mojangles", DefaultSize), loadGoogleSans() }; }

ImFont* FontLibrary::selected() {
    static const ClickGui* clickGui = ModuleManager::get<ClickGui>();
    return fonts[clickGui ? clickGui->getFont() : 0];
}
