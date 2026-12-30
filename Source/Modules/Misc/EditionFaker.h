#pragma once

#include <Modules/Module.h>

class EditionFaker : public Module {
public:
    EditionFaker();

    void onUpdate(LocalPlayer* player) override;
    int getDeviceOs() const;

private:
    struct Edition {
        const char* name;
        int deviceOs;
    };

    static constexpr Edition Editions[] = { { "Android", 1 }, { "iOS", 2 }, { "macOS", 3 }, { "Fire OS", 4 }, { "Gear VR", 5 }, { "HoloLens", 6 }, { "Windows 10", 7 },
        { "Windows", 8 }, { "TV", 10 }, { "PlayStation", 11 }, { "Switch", 12 }, { "Xbox", 13 }, { "Windows Phone", 14 }, { "Linux", 15 } };

    static std::vector<std::string> editionNames();

    ModeSetting* edition;
};
