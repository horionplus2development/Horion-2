#pragma once

#include <ImGui/Imgui.h>
#include <string>
#include <vector>

class FontLibrary {
public:
    static std::vector<std::string> names();
    static void load();
    static ImFont* selected();

private:
    static constexpr float DefaultSize = 17.0f;

    static ImFont* loadGoogleSans();

    static inline std::vector<ImFont*> fonts;
};
