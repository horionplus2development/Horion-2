#pragma once

#include <Modules/Module.h>

class ClientTheme : public Module {
public:
    ClientTheme();

    void onEnable() override;

    int getSelected() const { return colors->selected; }

private:
    ModeSetting* colors;
};
